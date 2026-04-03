///////////////////////////FUNCTIONS///////////////////////////

struct arena createArena(int size){
	void * pointer = malloc(size);
	struct arena arenaOut = {pointer,size,0}; 
	return arenaOut;
}

void freeArena(struct arena * a){
	free(a->p);
	a->p = NULL;
	a->cap = 0;
	a->offset = 0;
}

void * allocArena(struct arena * arena, size_t size){
	void * p = arena->p + arena->offset;
	arena->offset = size;
	return p;
}

void printStr(struct string str){
	for (int i=0;i<str.len;i++){
		printf("%c",str.p[i]);
	}
}

void printUint8Arr(struct uint8Arr uint8Arr){
	for(int i=0;i<uint8Arr.len-1;i++){
		printf("%i,",uint8Arr.p[i]);
	}
	printf("%i",uint8Arr.p[uint8Arr.len-1]);
}

void printPdvUint8Arr(struct pdvUint8Arr pdvUint8Arr){
	printf("p: ");
	printUint8Arr(pdvUint8Arr.pit);
	printf(" -- d: ");
	printUint8Arr(pdvUint8Arr.dur);
	printf(" -- v: ");
	printUint8Arr(pdvUint8Arr.vel);	
}

void printNote(struct note note){
	printf("pit:%i -- dur:%i -- vel:%i",note.pit,note.dur,note.vel);
}

void printMel(struct melody mel){
	for(int i=0;i<mel.len;i++){
		printNote(mel.p[i]);
		printf("\n");
	}
}

int countCommas(struct string str){
        int numCommas = 0;
        for(int i=0;i<str.len;i++){
                if(str.p[i] == ',') numCommas++;
        }
        return numCommas;       
}

struct pdvStr createPdvStr(struct string pitStr,struct string durStr, struct string velStr){
	struct pdvStr pdvStr = {pitStr,durStr,velStr};
	return pdvStr;
}

struct note createNote(uint8_t pitUint8, uint8_t durUint8, uint8_t velUint8){
	struct note note = {pitUint8,durUint8,velUint8};
	return note;
}

struct pdvUint8Arr createPdvUint8Arr(struct uint8Arr pitUint8Arr,struct uint8Arr durUint8Arr, struct uint8Arr velUint8Arr){
	struct pdvUint8Arr pdvUint8Arr = {pitUint8Arr,durUint8Arr,velUint8Arr};
	return pdvUint8Arr;
}

uint8_t pitLetterToUint8(char letter) {
    switch (letter) {
        case 'c': return 0;
        case 'C': return 0;
        case 'd': return 2;
        case 'D': return 2;
        case 'e': return 4;
        case 'E': return 4;
        case 'f': return 5;
        case 'F': return 5;
        case 'g': return 7;
        case 'G': return 7;
        case 'a': return 9;
        case 'A': return 9;
        case 'b': return 11;
        case 'B': return 11;
        default:  return 99;
    }
}

uint8_t sharpOrFlat(char accidental){
	switch (accidental){
		case '#': return 1;
		case 'b': return -1;
		default: return 0;
	}
}

uint8_t pitTokToUint8(struct string pitTok){
	uint8_t integer = pitLetterToUint8(pitTok.p[0]);
	if (integer>0) integer += sharpOrFlat(pitTok.p[1]);
	if (pitTok.p[pitTok.len-2] == '-' && pitTok.p[pitTok.len-1] == '1') return integer;
	else return integer + ((pitTok.p[pitTok.len-1]-47) * 12);
}

uint8_t numStrToUint8 (struct string str){
	uint8_t integer=0;
	for (uint8_t i=0;i<str.len;i++){
        	if (str.p[i]>=48 && str.p[i]<=57){
            		integer = integer*10+(str.p[i]-48);
        	}		
        	else break;
    	}
	return integer;
}

struct string strTok(struct string str, uint8_t offset, char delimiter){
	char * tokP = malloc(8);
	struct string token = {tokP,0,8};
	for(uint8_t i=offset;i<str.len;i++){
		if(str.p[i] != delimiter && i != str.len-1) token.p[i-offset] = str.p[i];
		if(str.p[i] == delimiter) {
			token.len = i-offset;
			break;
		} 
		if(i == str.len-1){
			token.p[i-offset] = str.p[i];
			token.len = i-offset+1;
			break;
		}
	}
	return token;
}

struct uint8Arr pitStrToUint8Arr(struct string str){
	struct uint8Arr uint8Arr = {malloc(MEDIUM),countCommas(str)+1,MEDIUM};
	uint8_t offset = 0;
	struct string tok = {malloc(TINY),TINY-1,TINY};
	for(uint8_t j=0;j<uint8Arr.len;j++){
		tok = strTok(str,offset,',');
		uint8Arr.p[j] = pitTokToUint8(tok);
		offset+=(tok.len+1);
	}
	return uint8Arr;
}

struct uint8Arr durVelStrToUint8Arr(struct string str){
	struct uint8Arr uint8Arr = {malloc(MEDIUM),countCommas(str)+1,MEDIUM};
	uint8_t offset = 0;
	struct string tok = {malloc(TINY),TINY-1,TINY};
	for(uint8_t j=0;j<uint8Arr.len;j++){
		tok = strTok(str,offset,',');
		uint8Arr.p[j] = numStrToUint8(tok);
		offset+=(tok.len+1);
	}
	return uint8Arr;
}

struct pdvUint8Arr pdvStrToPdvUint8Arr(struct pdvStr pdvStr){
	struct pdvUint8Arr pdvUint8Arr = 
		createPdvUint8Arr(
			pitStrToUint8Arr(pdvStr.pit),
			durVelStrToUint8Arr(pdvStr.dur),
			durVelStrToUint8Arr(pdvStr.vel)
		);
	return pdvUint8Arr;
}

uint8_t getGCF3(uint8_t a,uint8_t b,uint8_t c){
	while (b != 0){
        	uint8_t temp = b;
        	b = a % b;
        	a = temp;
    	}
	while (c != 0){
	 	uint8_t temp = c;
		c = a % c;
		a = temp;
	}
	return a;
}

uint8_t getIsoRhyMelLen(struct pdvUint8Arr pdvUint8Arr){
	uint16_t melLen = pdvUint8Arr.pit.len * pdvUint8Arr.dur.len * pdvUint8Arr.vel.len;
	uint16_t lensProduct = melLen;
	for (uint16_t i=0;i<=lensProduct;i+=getGCF3(pdvUint8Arr.pit.len,pdvUint8Arr.dur.len,pdvUint8Arr.vel.len)){
		if(i%pdvUint8Arr.pit.len==0 && i%pdvUint8Arr.dur.len==0 && i%pdvUint8Arr.vel.len==0 && i != 0){
			melLen = i;
			break;
		}
	}
	return melLen;

}

struct melody createIsoRhyMel(struct pdvUint8Arr pdvUint8Arr){
	uint16_t melLen = getIsoRhyMelLen(pdvUint8Arr);
	struct note * p = malloc(melLen * sizeof(struct note));
	struct melody mel =  {p,melLen,melLen};
	mel.p[0] = createNote(pdvUint8Arr.pit.p[0],pdvUint8Arr.dur.p[0],pdvUint8Arr.vel.p[0]);		
	for(int i=1;i<melLen;i++){
		mel.p[i] = createNote(
			pdvUint8Arr.pit.p[i%pdvUint8Arr.pit.len],
			pdvUint8Arr.dur.p[i%pdvUint8Arr.dur.len],
			pdvUint8Arr.vel.p[i%pdvUint8Arr.vel.len]
		);
	}	
	return mel;
}

uint16_t revBits16(uint16_t num) {
    uint16_t rev = 0;
    for (uint8_t i = 0; i < 16; i++) {
        rev <<= 1;         
        rev |= (num & 1);  
        num >>= 1;        
    }
    
    return rev;
}

uint32_t revBits32(uint32_t num) {
    uint16_t rev = 0;
    for (int i = 0; i < 32; i++) {
        rev <<= 1;         
        rev |= (num & 1);  
        num >>= 1;         
    }
    
    return rev;
}

void printBiUint8(uint8_t integer){
	for (int8_t i = 7; i >= 0; i--){
		printf("%d", (integer >> i) & 1);
		if (i % 4 == 0) printf(" ");
	}
	printf("(%i)",integer);
}

void printBiUint16(uint16_t integer){
	for (int8_t i = 15; i >= 0; i--) { 
		printf("%d", (integer >> i) & 1);
		if (i % 4 == 0) printf(" ");
	}
	printf("(%i)",integer);
}

void printBiUint32(uint32_t integer){
	for (int8_t i = 31; i >= 0; i--) {
		printf("%d", (integer >> i) & 1);
		if (i % 4 == 0) printf(" ");
	}
	printf("(%i)",integer);
}

void printMidiHeader(struct midiHeaderChunk midiHeader){
	printf("id = ");
	printStr(midiHeader.id);
	printf("\nlen = ");
	printBiUint32(midiHeader.len);
	printf("\nformat = ");
	printBiUint16(midiHeader.format);
	printf("\nnTracks = ");
	printBiUint16(midiHeader.nTracks);
	printf("\nbeatDiv = ");
	printBiUint16(midiHeader.beatDiv);
}

void printMidiNoteEvent(struct midiNoteEvent midiNoteEvent){
	printf("del = ");
	printBiUint32(midiNoteEvent.del);
	printf("\nonOffAndChannel = ");
	printBiUint8(midiNoteEvent.onOffAndChannel);
	printf("\npit = ");
	printBiUint8(midiNoteEvent.pit);
	printf("\nvel = ");
	printBiUint8(midiNoteEvent.vel);
}

void printMidiNoteEventList(struct midiNoteEventList eventList){
	for(uint32_t i = 0;i<eventList.len;i++){
		printf("~~~ event %i ~~~\n",i);
		printMidiNoteEvent(eventList.p[i]);
		printf("\n");
	}
}

void printMidiTrackChunk(struct midiTrackChunk trackChunk){
	printf("id: ");
	printStr(trackChunk.id);
	printf("\nlen: ");
	printBiUint32(trackChunk.len);
	printf("\nnote events: ");
	printMidiNoteEventList(trackChunk.noteEvents);
	printf("end track chunk: ");
	printBiUint32(trackChunk.endTrack);
}

struct midiHeaderChunk createMidiHeader(uint16_t nTracks, uint16_t beatDiv){
	struct string MThd  = {"MThd",4,5};
	struct midiHeaderChunk midiHeader;
	midiHeader.id = MThd;
	midiHeader.len = 1610612736; //6 in little endian binary 
	midiHeader.format = 0;
	midiHeader.nTracks = revBits16(nTracks);
	midiHeader.beatDiv = beatDiv;
	return midiHeader;
}

struct midiNoteEvent createMidiNoteEvent(struct note note, uint8_t onOff, uint8_t midiChannel){
	struct midiNoteEvent noteEvent;
	noteEvent.del = 0;
	noteEvent.onOffAndChannel = ((onOff + 8)*16) + midiChannel;//onOff: off = 0 // on = 1
	noteEvent.pit = note.pit;
	noteEvent.vel = note.vel;
	return noteEvent;
}	

struct midiNoteEventList createMidiNoteEventList(struct melody mel, uint8_t midiChannel){
	struct midiNoteEvent * eventP = malloc(sizeof(struct note) * (mel.len*2));
	struct midiNoteEventList eventList = {eventP,mel.len*2,KB};
	for(uint32_t i=0;i<mel.len;i++){
		eventList.p[i*2] = createMidiNoteEvent(mel.p[i],1,midiChannel);
		eventList.p[(i*2)+1] = createMidiNoteEvent(mel.p[i],0,midiChannel);
		eventList.p[(i*2)+1].del = mel.p[i].dur;
	}
	return eventList;
}

struct midiTrackChunk createMidiTrackChunk(struct midiNoteEventList eventList){
	struct midiTrackChunk trackChunk;
	struct string MTrk = {"MTrk",4,5};
	trackChunk.id = MTrk; //ascii: MTrk (start track chunk)
	trackChunk.len = (eventList.len * 7) + 4; //(numMidiNoteMessages * numBytesPerMessage) + <numBytesInEndTrack> 
	trackChunk.noteEvents = eventList;
	trackChunk.endTrack = 16723712; //Hex 00 (delta time) FF 2F 00 (endTrackChunk)
	return trackChunk;
}

struct smf createMelSmf(struct melody mel, uint16_t beatDiv){
	struct smf smf;
	smf.header = createMidiHeader(1,beatDiv);
	smf.track = createMidiTrackChunk(createMidiNoteEventList(mel,0));
	return smf;
}

void printSmf(struct smf smf){
	printMidiHeader(smf.header);
	printMidiTrackChunk(smf.track);
}
