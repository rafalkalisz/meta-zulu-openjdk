SUMMARY = "Azul Zulu OpenJDK"
HOMEPAGE = "https://www.azul.com/downloads/zulu-community/"
LICENSE = "GPL-2.0-with-classpath-exception"

COMPATIBLE_HOST = "(x86_64|arm|aarch64).*-linux"

JDK_HOME = "${libdir}/jvm/${BPN}"
JRE_HOME = "${JDK_HOME}/jre"

do_configure[noexec] = "1"
do_compile[noexec] = "1"

# TODO: eventually remove the debug dirs entirely
INSANE_SKIP:${PN} += "debug-files"
INHIBIT_PACKAGE_DEBUG_SPLIT = "1"

RDEPENDS:${PN} += " \
    zlib \
    libx11 \
    libxext \
    libxrender \
    libxtst \
    libxi \
    alsa-lib \
"

do_install() {


    # Copy all files from source to JDK_HOME
    install -d ${D}${JDK_HOME}
    cp -r ${S}/* ${D}${JDK_HOME}/
    
    # Create executable syslinks 
    install -d ${D}${bindir}
    for prog in java javac jar javadoc javap jconsole; do
        if [ -f ${D}${JDK_HOME}/bin/$prog ]; then
            ln -sf ${JDK_HOME}/bin/$prog ${D}${bindir}/$prog
        fi
    done

    # Set file permissions
    find ${D}${JDK_HOME} -type f -name "*.so" -exec chmod 755 {} \;
    find ${D}${JDK_HOME}/bin -type f -exec chmod 755 {} \;

    # Workaround for dynamic linker issue on x86_64 (binaries pointing to /lib64 instead of /lib)
    install -d ${D}/lib64
    ln -sf ../lib/ld-linux-x86-64.so.2 ${D}/lib64/ld-linux-x86-64.so.2

}

PACKAGES = "${PN} ${PN}-dev"

FILES:${PN} = "\
    ${JDK_HOME} \
    ${bindir}/java \
    ${bindir}/javac \
    ${bindir}/jar \
    ${bindir}/javadoc \
    ${bindir}/javap \
    ${bindir}/jconsole \
    ${sysconfdir}/profile.d \
    /lib64/ld-linux-x86-64.so.2 \
"
FILES:${PN}-dev = "${JDK_HOME}/include ${JDK_HOME}/lib/*.jar "

PROVIDES = "virtual/java"

do_install:append() {
    install -d ${D}${sysconfdir}/profile.d
    echo "export JAVA_HOME=${JDK_HOME}" > ${D}${sysconfdir}/profile.d/java-env.sh
    echo "export JRE_HOME=${JRE_HOME}" >> ${D}${sysconfdir}/profile.d/java-env.sh
    echo "export PATH=\$JAVA_HOME/bin:\$PATH" >> ${D}${sysconfdir}/profile.d/java-env.sh
    echo "export LD_LIBRARY_PATH=/usr/lib/jvm/zulu-openjdk11-x64/lib/jli" >> ${D}${sysconfdir}/profile.d/java-env.sh
}

