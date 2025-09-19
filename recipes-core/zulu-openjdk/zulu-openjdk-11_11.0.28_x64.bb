require zulu-openjdk.inc

ZULU_ARCH="x64"

PN = "zulu-openjdk11-${ZULU_ARCH}"
PV = "11.0.28"
ZULU_VERSION = "11.82.19"

SRC_URI="https://cdn.azul.com/zulu/bin/zulu${ZULU_VERSION}-ca-jdk${PV}-linux_${ZULU_ARCH}.tar.gz"
SRC_URI[sha256sum]="b34a75da63dab5f61ac342290000c1a51de3023049e2b30da89393f5f0b79759"

S = "${WORKDIR}/zulu${ZULU_VERSION}-ca-jdk${PV}-linux_${ZULU_ARCH}"

LIC_FILES_CHKSUM = "file://legal/java.base/LICENSE;md5=3e0b59f8fac05c3c03d4a26bbda13f8f"
