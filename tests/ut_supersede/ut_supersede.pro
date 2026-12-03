!include(../tests.pri) : error( "Unable to include test.pri" )

TARGET = ut_supersede

HEADERS += $$COMMHISTORYDSRCDIR/supersede.h
SOURCES += ut_supersede.cpp \
           $$COMMHISTORYDSRCDIR/supersede.cpp

DESTDIR = ../bin
