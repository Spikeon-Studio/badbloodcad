import os
import subprocess
import tempfile
import time
import unittest
from pathlib import Path

SCRIPT = Path(__file__).resolve().parent.parent / 'container/limit-stores.sh'
DAY_S = 24 * 60 * 60


class LimitStores(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.cache = Path(folder.name)
        self.store = self.cache / 'store-checks-1'

    def fill(self, store, megabytes):
        store.mkdir()
        (store / 'code').write_bytes(os.urandom(megabytes << 20))

    def run_script(self, **env):
        r = subprocess.run(['bash', str(SCRIPT)], env={**os.environ, 'BLOOD_DB': str(self.store), **env},
                           capture_output=True, text=True, check=True)
        self.assertEqual(r.stdout, '')
        return r.stderr

    def test_a_new_store_is_reported_as_empty(self):
        self.assertIn('store: empty', self.run_script())

    def test_a_store_with_code_is_kept_and_reported_with_its_size(self):
        self.fill(self.store, 3)
        self.assertRegex(self.run_script(), r'store: found [34] MB')
        self.assertTrue((self.store / 'code').exists())

    def test_a_store_above_the_limit_starts_again_and_is_reported_as_empty(self):
        self.fill(self.store, 3)
        self.assertIn('store: empty', self.run_script(STORE_LIMIT_MB='2'))
        self.assertFalse((self.store / 'code').exists())

    def test_only_a_store_that_nobody_used_for_14_days_goes(self):
        for name, days in {'store-old': 16, 'store-recent': 10, 'packages': 16}.items():
            self.fill(self.cache / name, 0)
            then = time.time() - days * DAY_S
            os.utime(self.cache / name, (then, then))
        self.run_script()
        self.assertEqual({p.name for p in self.cache.iterdir()}, {'store-recent', 'packages', self.store.name})


if __name__ == '__main__':
    unittest.main()
