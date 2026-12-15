!include(../tests.pri) : error( "Unable to include test.pri" )

TARGET = ut_reactions
PKGCONFIG += TelepathyQt5

HEADERS += $$COMMHISTORYDSRCDIR/reactions.h
SOURCES += ut_reactions.cpp \
           $$COMMHISTORYDSRCDIR/reactions.cpp

DESTDIR = ../bin
