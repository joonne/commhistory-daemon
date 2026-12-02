!include(../tests.pri) : error( "Unable to include test.pri" )

TARGET = ut_readannouncement

HEADERS += $$COMMHISTORYDSRCDIR/readannouncement.h
SOURCES += ut_readannouncement.cpp \
           $$COMMHISTORYDSRCDIR/readannouncement.cpp

DESTDIR = ../bin
