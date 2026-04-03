#include <stdio.h>
#include <stdlib.h>
#include "halfStep_dataStructures.c"
#include "halfStep_functions.c"

int main(){
	// test data to write to midi file
	struct note testNote1 = {64,4,100};
	struct note testNote2 = {62,4,50};
	struct note testNote3 = {60,4,100};
	struct note testMelP[3] = {testNote1,testNote2,testNote3};
	struct melody testMel;
	testMel.p = testMelP;
	testMel.len = 3;
	testMel.cap = 3;
	struct smf testSmf = createMelSmf(testMel,4);
	// create midi file
	FILE * midiFilePtr;
	midiFilePtr = fopen("testMidiFile.mid","wb");
	if (midiFilePtr == NULL){
		printf("fopen() failed.\n");
	};
	// write data to file
	int fwriteReturn = 0;
	fwriteReturn = fwrite(&testSmf,sizeof(struct smf),1,midiFilePtr); 
	// test if write sucessful
	if (fwriteReturn == 0) printf("fwrite failed.\n");
	else printf("fwrite success!");
	// close	
	fclose(midiFilePtr);
	return 0;
}
