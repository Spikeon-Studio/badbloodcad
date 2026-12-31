# The development container: Blood, clang, and the memory checker (AddressSanitizer).
FROM ubuntu:26.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
    ca-certificates curl git binutils clang lld libstdc++-15-dev libclang-rt-21-dev \
    && rm -rf /var/lib/apt/lists/*
ARG VER=0.0.26
RUN set -eu; cd /tmp; a=blood-$VER-linux-x86_64.tar.gz; b=https://github.com/anomalyco/blood/releases/download/v$VER; \
    curl -fsSL "$b/$a" -o "$a"; curl -fsSL "$b/SHA256SUMS.txt" -o S; grep "  $a\$" S > s1; sha256sum -c s1; \
    mkdir -p /opt/blood; tar -xzf "$a" -C /opt/blood; rm -f "$a" S s1; test -s /opt/blood/std-store/sysroot.k2
ENV PATH=/opt/blood:$PATH
# A new volume gets the access rights of this folder, so each user can write to the cache.
RUN mkdir /cache && chmod 1777 /cache
RUN blood --version && clang --version | head -1
