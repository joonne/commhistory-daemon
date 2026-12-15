!include(../tests.pri) : error( "Unable to include test.pri" )

TARGET = ut_attachments
PKGCONFIG += TelepathyQt5

HEADERS += $$COMMHISTORYDSRCDIR/attachments.h
SOURCES += ut_attachments.cpp \
           $$COMMHISTORYDSRCDIR/attachments.cpp

DESTDIR = ../bin
