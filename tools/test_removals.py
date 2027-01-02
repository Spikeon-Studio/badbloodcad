import unittest

import removals


def diff(path, before, after):
    """A diff with no context that takes all the lines of `before` away and adds all the lines of `after`."""
    return '\n'.join([f'diff --git a/{path} b/{path}', f'--- a/{path}', f'+++ b/{path}', '@@ -1 +1 @@',
                      *(f'-{line}' for line in before), *(f'+{line}' for line in after)])


def lost(path, before, after=()):
    return [(loss.kind, loss.name) for loss in removals.losses(diff(path, before, after))]


class Functions(unittest.TestCase):
    def test_each_form_of_a_blood_function_is_found(self):
        for line, name in {
            'pub fn cube(x: f64) -> Solid needs { Kernel } {': 'cube',
            'pub fn Solid.cut(self: Solid, other: Solid) -> Solid {': 'Solid.cut',
            'priv fn largest<T: Ord>(items: [T]) -> T {': 'largest',
            '    priv fn volume(@ptr mut out: f64, s: Shape) -> i32 = "bc_volume"': 'volume',
            '    fn volume(s: u32) -> f64 {': 'volume',
        }.items():
            self.assertEqual(lost('lib/a.blood', [line]), [('function', name)], line)

    def test_each_form_of_a_c_function_is_found(self):
        for line, name in {
            'double volume(const TopoDS_Shape &s) {': 'volume',
            'int32_t bc_volume(void *p, uint32_t a, double *out) {': 'bc_volume',
            'int32_t bc_curves(void *p, const int32_t *kinds, size_t n,': 'bc_curves',
            'std::vector<TopoDS_Edge> edges_of(const TopoDS_Wire &w) {': 'edges_of',
            'const Shape &at(Ctx *c, uint32_t i) { return c->shapes[i]; }': 'at',
        }.items():
            self.assertEqual(lost('lib/shim/a.cpp', [line]), [('function', name)], line)

    def test_a_c_line_that_defines_no_function_is_not_found(self):
        for line in ['double volume(const TopoDS_Shape &s);', '    return put(c, s, out);', 'struct Edge {',
                     'extern "C" {', '// The volume (in cubic mm) of a solid', '#define OK(x) (x)']:
            self.assertEqual(lost('lib/shim/a.hpp', [line]), [], line)

    def test_a_function_with_a_new_body_or_a_new_signature_is_not_lost(self):
        self.assertEqual(lost('lib/a.blood', ['pub fn cube(x: f64) -> Solid {'], ['pub fn cube(y: f64) -> Solid {']), [])

    def test_a_function_that_moves_to_a_different_file_is_not_lost(self):
        text = diff('lib/a.blood', ['fn f() {}'], []) + '\n' + diff('lib/b.blood', [], ['fn f() {}'])
        self.assertEqual(removals.losses(text), [])

    def test_a_helper_of_a_python_test_is_not_a_lost_function(self):
        self.assertEqual(lost('tools/test_a.py', ['def helper():']), [])


class Tests(unittest.TestCase):
    def test_a_deleted_blood_test_is_found(self):
        line = 'test "a cube has 6 sides" { assert cube(1.0)?.sides() == 6 }'
        self.assertEqual(lost('lib/a.blood', [line]), [('test', 'a cube has 6 sides')])

    def test_a_deleted_blood_test_with_parameters_is_found(self):
        line = 'test "each cube has 6 sides" (seed: u64, mut t: std.Tape) {'
        self.assertEqual(lost('lib/a.blood', [line]), [('test', 'each cube has 6 sides')])

    def test_a_lost_assertion_is_found(self):
        self.assertEqual(lost('lib/a.blood', ['    assert a == 1', '    assert b == 2'], ['    assert a == 1']),
                         [('assertion', '1 fewer')])

    def test_two_assertions_on_one_line_count_as_two(self):
        self.assertEqual(lost('lib/a.blood', ['    if x { assert a } else { assert b }'], ['    assert a']),
                         [('assertion', '1 fewer')])

    def test_the_word_assert_in_a_text_or_in_a_comment_is_not_an_assertion(self):
        self.assertEqual(lost('lib/a.blood', ['    // assert the volume', '    let s = "assert"']), [])

    def test_a_new_skip_is_found(self):
        self.assertEqual(lost('lib/a.blood', [], ['@skip("slow")']), [('skip', '@skip("slow")')])

    def test_a_skip_that_stays_is_not_new(self):
        self.assertEqual(lost('lib/a.blood', ['@skip("slow")'], ['@skip("slow")']), [])


class Reasons(unittest.TestCase):
    LOSS = removals.Loss('function', 'Solid.cut', 'lib/solid/ops.blood')

    def reason(self, text, folder_is_gone=False):
        return removals.reason_for(self.LOSS, [text], lambda _folder: folder_is_gone)

    def test_a_line_with_the_name_gives_the_reason(self):
        self.assertTrue(self.reason('`Solid.cut`: no caller is left'))

    def test_a_line_with_the_file_gives_the_reason(self):
        self.assertTrue(self.reason('`lib/solid/ops.blood`: no caller is left'))

    def test_a_line_with_a_folder_gives_the_reason_only_if_the_folder_is_gone(self):
        self.assertIsNone(self.reason('`lib/solid`: no caller is left'))
        self.assertTrue(self.reason('`lib/solid`: no caller is left', folder_is_gone=True))

    def test_a_name_with_no_reason_is_not_sufficient(self):
        self.assertIsNone(self.reason('`Solid.cut` removed'))


if __name__ == '__main__':
    unittest.main()
