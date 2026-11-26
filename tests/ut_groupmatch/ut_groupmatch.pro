!include(../tests.pri) : error( "Unable to include test.pri" )

TARGET = ut_groupmatch

HEADERS += $$COMMHISTORYDSRCDIR/groupmatch.h
SOURCES += ut_groupmatch.cpp \
           $$COMMHISTORYDSRCDIR/groupmatch.cpp

DESTDIR = ../bin
