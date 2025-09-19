require zulu-openjdk.inc

ZULU_ARCH="aarch64"

PN = "zulu-openjdk11-${ZULU_ARCH}"
PV = "11.0.28"
ZULU_VERSION = "11.82.19"

SRC_URI="https://cdn.azul.com/zulu/bin/zulu${ZULU_VERSION}-ca-jdk${PV}-linux_${ZULU_ARCH}.tar.gz"
SRC_URI[sha256sum]="f90d9eb822f68cacd536144660b43402fc8a8e922358d67e84609d7828070e6b"

S = "${WORKDIR}/zulu${ZULU_VERSION}-ca-jdk${PV}-linux_${ZULU_ARCH}"

LIC_FILES_CHKSUM = "file://legal/java.base/LICENSE;md5=3e0b59f8fac05c3c03d4a26bbda13f8f"

# Fixes for QA errors when building on x64 host
INSANE_SKIP:${PN} += "arch debug-files ldflags file-rdeps"
INHIBIT_PACKAGE_STRIP = "1"
INHIBIT_SYSROOT_STRIP = "1"