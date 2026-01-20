OS := $(shell uname)
ifeq ($(OS),Darwin)
	CC	= /opt/homebrew/bin/g++-15
	CFLAGS  = -O3 -std=c++14 -w -march=native -I. -I/opt/homebrew/opt/boost/include
	LDFLAGS =
else
	CC      = g++
	CFLAGS  = -O3 -mavx -std=c++14 -w -I.
	LDFLAGS =
endif

SOURCES = indexes/aLIT/containers/relation.cpp indexes/aLIT/containers/offsets_templates.cpp indexes/aLIT/containers/offsets.cpp indexes/aLIT/containers/buffer.cpp indexes/aLIT/indices/hierarchicalindex.cpp indexes/aLIT/indices/hint_m_dynamic_sec_attr.cpp indexes/aLIT/indices/live_index.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: aHINT RTree AITTI

aHINT: $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) indexes/aLIT/containers/relation.o indexes/aLIT/indices/hierarchicalindex.o indexes/aLIT/indices/hint_m_dynamic_sec_attr.o main_aHINT.cpp -o query_aHINT.exe $(LDADD)

RTree: indexes/aLIT/containers/relation.o
	$(CC) $(CFLAGS) $(LDFLAGS) indexes/aLIT/containers/relation.o main_RTree.cpp -o query_RTree.exe $(LDADD)

AITTI: indexes/aLIT/containers/relation.o
	$(CC) $(CFLAGS) $(LDFLAGS) indexes/aLIT/containers/relation.o indexes/aitti/aitti.cpp main_AITTI.cpp -o query_AITTI.exe $(LDADD) -Iindexes/aitti

.cpp.o:
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf indexes/aLIT/containers/*.o
	rm -rf indexes/aLIT/indices/*.o
	rm -rf *.exe
