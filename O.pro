QT = core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

# CONFIG += c++17 cmdline
CONFIG += c++17
# CONFIG -= console

TEMPLATE = app
DESTDIR = $$PWD/bin

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

DEFINES += QT_DEBUG

SOURCES += \
        src/border_signal.cpp \
        src/data_module.cpp \
        src/main.cpp \
        src/main_window.cpp \
        src/my_cell.cpp \
        src/mylabel.cpp \
        src/unit_thread.cpp \
        src/united_calculation.cpp

HEADERS += \
    src/border_signal.h \
    src/data_module.h \
    src/main_window.h \
    src/my_cell.h \
    src/mylabel.h \
    src/unit_thread.h \
    src/united_calculation.h

# isEmpty(QMAKE_LRELEASE) {
#     win32:QMAKE_LRELEASE = $$[QT_INSTALL_BINS]\\lrelease.exe
#     !exists($$QMAKE_LRELEASE) { QMAKE_LRELEASE = lrelease }
# }
# updateqm.input = TRANSLATIONS
# #updateqm.output = $$DESTDIR/translations/${QMAKE_FILE_BASE}.qm
# updateqm.output = translation/${QMAKE_FILE_BASE}.qm
# updateqm.commands = $$QMAKE_LRELEASE ${QMAKE_FILE_IN} -qm translation/${QMAKE_FILE_BASE}.qm
# updateqm.CONFIG += no_link target_predeps
# QMAKE_EXTRA_COMPILERS += updateqm

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
