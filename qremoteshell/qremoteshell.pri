INCLUDEPATH *= $$PWD
LIBS *= -L$$APP_BUILD_TREE -lqremoteshell

unix {
    # libssh (con DSA) está en /usr/local/lib64 junto a una OpenSSL 3.2.2 propia.
    # El linker toma esa libcrypto.so.3 al resolver dependencias indirectas, y choca con la
    # libssl.so.3 del sistema (p.ej. la que pide libcurl) desde Fedora 45. En runtime el
    # RUNPATH no es transitivo y libssh ya usa la libcrypto.so.3 del sistema, así que
    # indicarle al linker que busque primero en /usr/lib64 replica lo que pasa al ejecutar.
    QMAKE_LFLAGS *= -Wl,-rpath-link,/usr/lib64
}
