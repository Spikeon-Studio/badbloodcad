# The native libraries of badbloodcad: OCCT, Manifold, and the shim.
# Ubuntu 24.04 is the oldest system that badbloodcad supports, so the libraries come from there.
# KERNELS is `compiled` to compile OCCT, Manifold, and FreeType, or `downloaded` to use the published file.
ARG KERNELS=compiled
FROM ubuntu:24.04 AS tools
RUN apt-get update -qq && DEBIAN_FRONTEND=noninteractive apt-get install -y -qq --no-install-recommends \
    ca-certificates git cmake ninja-build g++ python3 >/dev/null && rm -rf /var/lib/apt/lists/*

FROM tools AS manifold
ARG MANIFOLD=v3.5.5
RUN set -eu; git clone -q --depth 1 -b $MANIFOLD https://github.com/elalish/manifold /src; cd /src; \
    cmake -S . -B b -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
      -DMANIFOLD_PAR=OFF -DMANIFOLD_TEST=OFF -DMANIFOLD_PYBIND=OFF -DMANIFOLD_JSBIND=OFF -DMANIFOLD_CBIND=ON \
      -DMANIFOLD_CROSS_SECTION=ON -DCMAKE_INSTALL_PREFIX=/opt/manifold >/tmp/c.log 2>&1 || { tail -30 /tmp/c.log; exit 1; }; \
    cmake --build b >/tmp/b.log 2>&1 || { tail -30 /tmp/b.log; exit 1; }; cmake --install b >/dev/null; \
    mkdir -p /out/lib /out/include; { echo "create /out/lib/libbadbloodcad_manifold.a"; \
      find /opt/manifold -name '*.a' | sort | sed 's/^/addlib /'; echo save; echo end; } | ar -M; \
    ranlib /out/lib/libbadbloodcad_manifold.a; cp -r /opt/manifold/include/manifold /out/include/; cp LICENSE /out/LICENSE.manifold

# BUILD_RELEASE_DISABLE_EXCEPTIONS=OFF keeps the range checks of OCCT, which a release build removes. With them, a wrong
# index is an error with a message, and not a read of the wrong memory. The library is 17 % larger.
FROM tools AS occt
ARG OCCT=V8_0_1
ARG COMMIT=b8f597c677811d1f9f4d8a97f5ae2825c0353a42
RUN set -eu; git clone -q --depth 1 -b $OCCT https://github.com/Open-Cascade-SAS/OCCT /src 2>/dev/null; cd /src; \
    test "$(git rev-parse HEAD)" = $COMMIT; \
    cmake -S . -B b -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_RELEASE_DISABLE_EXCEPTIONS=OFF \
      -DBUILD_LIBRARY_TYPE=Static -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
      -DBUILD_MODULE_ApplicationFramework=OFF -DBUILD_MODULE_DataExchange=OFF -DBUILD_MODULE_Draw=OFF \
      -DBUILD_MODULE_FoundationClasses=OFF -DBUILD_MODULE_ModelingAlgorithms=OFF -DBUILD_MODULE_ModelingData=OFF \
      -DBUILD_MODULE_Visualization=OFF -DBUILD_MODULE_DETools=OFF \
      "-DBUILD_ADDITIONAL_TOOLKITS=TKDESTEP TKBO TKBool TKMesh TKPrim TKOffset TKXCAF" -DBUILD_DOC_Overview=OFF \
      -DBUILD_GTEST=OFF -DUSE_FREETYPE=OFF -DUSE_TK=OFF -DUSE_TCL=OFF -DUSE_OPENGL=OFF -DUSE_GLES2=OFF -DUSE_XLIB=OFF \
      -DUSE_TBB=OFF -DUSE_FREEIMAGE=OFF -DUSE_RAPIDJSON=OFF -DUSE_VTK=OFF >/tmp/c.log 2>&1 || { tail -40 /tmp/c.log; exit 1; }; \
    ! grep -q DNo_Exception b/build.ninja
RUN set -eu; cd /src; nice ninja -C b -j"$(nproc)" >/tmp/b.log 2>&1 || { tail -40 /tmp/b.log; exit 1; }; \
    mkdir -p /out/lib; { echo "create /out/lib/libbadbloodcad_occt.a"; \
      ls b/lin64/gcc/lib/*.a | sed 's/^/addlib /'; echo save; echo end; } | ar -M; \
    strip --strip-debug /out/lib/libbadbloodcad_occt.a; ranlib /out/lib/libbadbloodcad_occt.a; \
    cp LICENSE_LGPL_21.txt OCCT_LGPL_EXCEPTION.txt /out/

# The headers in the build folder only include the source files by their absolute path, so copy the source files.
RUN set -eu; I=/out/include/opencascade; mkdir -p $I; \
    find /src/src \( -name '*.hxx' -o -name '*.lxx' -o -name '*.gxx' -o -name '*.pxx' -o -name '*.h' \) -exec cp -t $I {} +; \
    cp /src/b/include/opencascade/Standard_Version.hxx $I/

# FreeType reads the outlines of a font. It gets the bytes of the font, and needs no other library.
FROM tools AS freetype
ARG FREETYPE=VER-2-14-3
RUN set -eu; git clone -q --depth 1 -b $FREETYPE https://github.com/freetype/freetype /src 2>/dev/null; cd /src; \
    cmake -S . -B b -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
      -DFT_DISABLE_ZLIB=ON -DFT_DISABLE_BZIP2=ON -DFT_DISABLE_PNG=ON -DFT_DISABLE_HARFBUZZ=ON -DFT_DISABLE_BROTLI=ON \
      -DCMAKE_INSTALL_PREFIX=/opt/freetype >/tmp/c.log 2>&1 || { tail -30 /tmp/c.log; exit 1; }; \
    cmake --build b >/tmp/b.log 2>&1 || { tail -30 /tmp/b.log; exit 1; }; cmake --install b >/dev/null; \
    mkdir -p /out/lib /out/include; cp /opt/freetype/lib/libfreetype.a /out/lib/libbadbloodcad_freetype.a; \
    strip --strip-debug /out/lib/libbadbloodcad_freetype.a; ranlib /out/lib/libbadbloodcad_freetype.a; \
    cp -r /opt/freetype/include/freetype2 /out/include/; cp docs/FTL.TXT /out/LICENSE.freetype

# `native.sh` makes the name of the published file from all the text before this line.
FROM scratch AS compiled
COPY --from=manifold /out /
COPY --from=freetype /out /
COPY --from=occt /out/lib /lib
COPY --from=occt /out/include /include
COPY --from=occt /out/LICENSE_LGPL_21.txt /out/OCCT_LGPL_EXCEPTION.txt /

# The same files, from the GitHub release `native`. `publish.sh` puts them there.
FROM tools AS unpack
ARG FILE SUM
ADD --checksum=sha256:$SUM https://github.com/Spikeon-Studio/badbloodcad/releases/download/native/$FILE /native.tar.xz
RUN python3 -m tarfile -e /native.tar.xz /out
FROM scratch AS downloaded
COPY --from=unpack /out /

FROM ${KERNELS} AS source

FROM scratch AS kernels
COPY --from=source /lib /LICENSE.manifold /LICENSE.freetype /LICENSE_LGPL_21.txt /OCCT_LGPL_EXCEPTION.txt /lib/

FROM tools AS shim-build
COPY --from=source /include /usr/include
COPY shim /shim
RUN set -eu; mkdir -p /out/lib /o; cd /shim; \
    ls *.cpp | xargs -P 16 -I F g++ -std=c++17 -O2 -fPIC -Wall -Wno-deprecated-declarations -I/usr/include/opencascade \
      -I/usr/include/freetype2 -c F -o /o/F.o; \
    ar rcs /out/lib/libbadbloodcad_shim.a /o/*.o

FROM scratch AS shim
COPY --from=shim-build /out /
