!include(../tests.pri) : error( "Unable to include test.pri" )

TARGET = ut_sendernickname

HEADERS += $$COMMHISTORYDSRCDIR/sendernickname.h
SOURCES += ut_sendernickname.cpp \
           $$COMMHISTORYDSRCDIR/sendernickname.cpp

DESTDIR = ../bin
