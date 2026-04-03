#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

////////////////////////////////MACROS////////////////////////////////////

#define KB 1024
#define MB 1024*1024
#define GB 1024*1024*1024

#define TINY 8 // KB/218
#define SMALL 32 // KB/32
#define MEDIUM 128 // KB/8
#define LARGE 512 // KB/2
 
////////////////////////////////DATA STRUCTURES///////////////////////////
/////////////////////////////////ENCAPSULATOR/////////////////////////////
struct arena{
	void * p;
	size_t cap;
	size_t offset;
};

struct string{
        char * p;
        size_t len;
	size_t cap;
}; 

struct uint8Arr{
        uint8_t * p;
        size_t len;
	size_t cap;
};

struct uint32Arr{
	uint32_t * p;
	size_t len;
	size_t cap;
};

struct pdvStr{
        struct string pit,dur,vel;
};

struct pdvUint8Arr{
        struct uint8Arr pit,dur,vel;
}; 

struct note{
        uint8_t pit,dur,vel;
};
  
struct melody{
	struct note * p;
        uint8_t len;
	uint8_t cap;
};

//////////////////////////////CONSTRUCTOR///////////////////////////////

struct midiHeaderChunk{
	struct string id;
	uint32_t len;
	uint16_t format;
	uint16_t nTracks;
	uint16_t beatDiv;
};



struct midiNoteEvent{
	uint32_t del;
	uint8_t onOffAndChannel;
	uint8_t pit;
	uint8_t vel;
};

struct midiNoteEventList{
	struct midiNoteEvent * p;
	uint32_t len;
	uint32_t cap;
};

struct midiTrackChunk{
	struct string id;
	uint32_t len;
	struct midiNoteEventList noteEvents;
	uint32_t endTrack;
};

struct smf{
	struct midiHeaderChunk header;
	struct midiTrackChunk track;
};
