#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define BUFFER_SIZE 128
#define KB 1024
#define MB 1024*1024
#define GB 1024*1024*1024

#include "halfStep_dataStructures.c"
#include "halfStep_functions.c"

int main(){
	//~~~~~~~~~test printUint8Arr~~~~~~~~~~~~~~~
	uint8_t testPrintArrP[5] = {1,2,3,4,5};
	struct uint8Arr testPrintUint8Arr = {testPrintArrP,5,6};
	printf("test printUint8Arr\n");
	printUint8Arr(testPrintUint8Arr);
	printf("\n");
	//~~~~~~~~~~~~~~test countCommas~~~~~~~~
	printf("test countCommas\n");
	struct string testCommaStr1 = {"c4,d4,e4,f4,g4",14,15};
	printStr(testCommaStr1);
	printf(" -- 4:%i\n",countCommas(testCommaStr1));
	struct string testCommaStr2 = {"c#5,Eb3,f#4",11,12};
	printStr(testCommaStr2);
	printf(" -- 2:%i\n",countCommas(testCommaStr2));
	struct string testCommaStr3 = {"c-1,Bb2,g9,F3",13,14};
	printStr(testCommaStr3);
	printf(" -- 3:%i\n",countCommas(testCommaStr3));
	//~~~~~~~~~~~~~~test numStrToInt~~~~~~~~~~~~~~~~~~~~~~
	struct string testNumStr1 = {"1",1,2};
	struct string testNumStr2 = {"11",2,3};
	struct string testNumStr3 = {"23",2,3};
	struct string testNumStr4 = {"123",3,4};
	struct string testNumStr5 = {"3",1,2};
	struct string testNumStr6 = {"555",3,4};
	printf("test NumStrToInt\n");
	printf("1:%i -- ",numStrToUint8(testNumStr1));
	printf("11:%i -- ",numStrToUint8(testNumStr2));
	printf("23:%i -- ",numStrToUint8(testNumStr3));
	printf("123:%i -- ",numStrToUint8(testNumStr4));
	printf("3:%i -- ",numStrToUint8(testNumStr5));
	printf("555:%i\n",numStrToUint8(testNumStr6));
	//~~~~~~~~~~~~test createPdvStrBundle~~~~~~~~~~~~~
	struct string testPitStr1 = {"c4,d4,e4",8,9};
	struct string testDurStr1 = {"1,2,3,4",7,8};
	struct string testVelStr1 = {"1,2,3,4,5",9,10};
	struct pdvStr testPdvStr1 = createPdvStr(testPitStr1,testDurStr1,testVelStr1);
	printf("test createPdvStrbundle\n");
	printStr(testPdvStr1.pit);
	printf(" -- ");
	printStr(testPdvStr1.dur);
	printf(" -- ");
	printStr(testPdvStr1.vel);
	printf("\n");
	struct string testPitStr2 = {"c#6,db3,F#8,bb2",15,16};
	struct string testDurStr2 = {"1,2,3,4,5",9,10};
	struct string testVelStr2 = {"7,6,3,8,3,6",11,12};
	struct pdvStr testPdvStr2 = createPdvStr(testPitStr2,testDurStr2,testVelStr2);
	printStr(testPdvStr2.pit);
	printf(" -- ");
	printStr(testPdvStr2.dur);
	printf(" -- ");
	printStr(testPdvStr2.vel);
	printf("\n");
	//~~~~~~~~~~~~test strTok~~~~~~~~~~~~~~~
	printf("test strTok\n");
	struct string testTok1 = strTok(testPitStr1,3,',');
	printf("d4 = ");
	printStr(testTok1);
	printf(" -- len = %zu",testTok1.len);
	struct string testTok2 = strTok(testPitStr2,6,'b');
	printf("\n3,F#8, = ");
	printStr(testTok2);
	printf(" -- len = %zu",testTok2.len);
	struct string testTok3 = strTok(testPitStr2,12,',');
	printf("\nbb2 = ");
	printStr(testTok3);
	printf(" -- len = %zu",testTok3.len);
	printf("\n");
	//~~~~~~~~~~~~test pitStrToUint8Arr~~~~~~~~~~~~~~~~
	printf("test pitStrToUint8Arr\n");
	printf("60,62,64 = ");
	printUint8Arr(pitStrToUint8Arr(testPitStr1));
	printf("\n");
	printf("85,49,114,46 = ");
	printUint8Arr(pitStrToUint8Arr(testPitStr2));
	printf("\n");
	//~~~~~~~~~~test durVelStrToUint8Arr~~~~~~~~~~~~~
	printf("test durVelStrToINtArr\n");
	printf("1,2,3,4 = ");
	printUint8Arr(durVelStrToUint8Arr(testDurStr1));
	printf("\n");
	printf("1,2,3,4,5 = ");
	printUint8Arr(durVelStrToUint8Arr(testDurStr2));
	//~~~~~~~~~~test createPdvUint8Arr~~~~~~~~~~~~~~~~~
	struct pdvUint8Arr testPdvUint8Arr1 = 
		createPdvUint8Arr(
			pitStrToUint8Arr(testPitStr1),
			durVelStrToUint8Arr(testDurStr1),
			durVelStrToUint8Arr(testVelStr1)
		);
	//~~~~~~~~~~test printPdvUint8Arr~~~~~~~~~~~~~~~~~
	printf("\ntest printPdvUint8Arr\n");
	printPdvUint8Arr(testPdvUint8Arr1);
	//~~~~~~~~~~test pdvStrToPdvUint8Arr~~~~~~~~~~~~~~
	printf("\ntest pdvStrToPdvUint8Arr\n");
	struct pdvUint8Arr testPdvUint8Arr2 = pdvStrToPdvUint8Arr(testPdvStr2);
	printPdvUint8Arr(testPdvUint8Arr2);
	//~~~~~~~~~~~test pitTokToInt~~~~~~~~~~~~~~~~~~~~~
	struct string testPitTok1 = {"eb4",3,4};
	struct string testPitTok2 = {"g#4",3,4};
	struct string testPitTok3 = {"d7",2,3};
	printf("\ntest pitTokToInt\n");
	printf("63 = %i\n",pitTokToUint8(testPitTok1));
	printf("68 = %i\n",pitTokToUint8(testPitTok2));
	printf("98 = %i\n",pitTokToUint8(testPitTok3));
	//~~~~~~~~~~~test getIsoRhyMelLen~~~~~~~~~~~~~~~~~~
	printf("\ntest getIsoRhyMelLen\n");
	printf("60 = %i\n",getIsoRhyMelLen(testPdvUint8Arr1));	
	printf("60 = %i\n",getIsoRhyMelLen(testPdvUint8Arr2));
	//~~~~~~~~~~~~test createNote~~~~~~~~~~~~~~~~
	struct note testNote1 = {60,4,8};
	struct note testNote2 = {62,2,5};
	struct note testNote3 = {63,5,6};
	//~~~~~~~~~~~~test printNote~~~~~~~~~~~~~~~~~~~~~~ 	
	printf("test printNote\n");
	printNote(testNote1);
	printf("\n");
	printNote(testNote2);
	printf("\n");
	printNote(testNote3);
	printf("\n");
	//~~~~~~~~~~~~test printMel~~~~~~~~~~~~~~~~~
	struct note testMel1P[3] = {testNote1,testNote2,testNote3};
	struct melody testMel1 = {testMel1P,3,3};
	printf("test printMel\n");
	printMel(testMel1);
	//~~~~~~~~~~~test createIsoRhyMel~~~~~~~~~~~
	struct melody testIsoRhyMel1 = createIsoRhyMel(testPdvUint8Arr1);
	struct melody testIsoRhyMel2 = createIsoRhyMel(testPdvUint8Arr2);
	printf("test createIsoRhyMel(take 1)\n");
	printMel(testIsoRhyMel1);
	printf("test createIsoRhyMel(take 2)\n");
	printMel(testIsoRhyMel2);
	//~~~~~~~~~~~constructor example data~~~~~~~~~~~~~~~~~~
	struct note exNote1 = {64,16,6};
	struct note exNote2 = {62,9,7};
	struct note exNote3 = {60,8,5};
	struct note exMelP[3] = {exNote1,exNote2,exNote3};	
	struct melody exMelody1 = {exMelP,3,32};
	//~~~~~~~~print exMelody1~~~~~~~~~~~~~~~
	printf("\n~~~print exMelody1~~~\n");
	printMel(exMelody1);
	//~~~~~~~~~~~test create midi header~~~~~~~~~~~~~~~~~~~~
	struct midiHeaderChunk exMidiHeader1 = createMidiHeader(1,4);
	//~~~~~~~~test printMidiHeader~~~~~~~~~~~~~~~~~~~~~~~~~`
	printf("~~~test printMidiHeader~~~\n");
	printMidiHeader(exMidiHeader1);
	//~~~~~~~~test create midi note event~~~~~~~~~~~~~~
	struct midiNoteEvent exMidiNoteEvent1 = createMidiNoteEvent(exNote1,1,0);
	struct midiNoteEvent exMidiNoteEvent2 = createMidiNoteEvent(exNote2,1,0);
	struct midiNoteEvent exMidiNoteEvent3 = createMidiNoteEvent(exNote3,1,0);
	//~~~~~~~~test printMidiNoteEvent~~~~~~~~~~~~~
	printf("\n~~~test printMidiNoteEvent~~~\n");
	printf("\nexNote1\n");
	printMidiNoteEvent(exMidiNoteEvent1);
	printf("\nexNote2\n");
	printMidiNoteEvent(exMidiNoteEvent2);
	printf("\nexNote3\n");
	printMidiNoteEvent(exMidiNoteEvent3);
	//~~~~~~~~~test create midi note event list~~~~~~~~~~
	struct midiNoteEventList exMidiNoteEventList1 = createMidiNoteEventList(exMelody1,0);
	//~~~~~~~~test printMidiNoteEventList~~~~~~~~~~~~~~~
	printf("\n~~~test printMidiNoteEventList (exMelody1)~~~\n");
	printMidiNoteEventList(exMidiNoteEventList1);
	//~~~~~~~~test create midi track chunk~~~~~~~~~~~~~~
	struct midiTrackChunk exMidiTrackChunk1 = createMidiTrackChunk(exMidiNoteEventList1);
	//~~~~~~~~test printMidiTrackChunk~~~~~~~~~~~~~~~~~~
	printf("\n~~~test printMidiTrackChunk!!!!~~~\n");
	printMidiTrackChunk(exMidiTrackChunk1);
	//~~~~~~~~test createMelSmf~~~~~~~~~~~~~~~~~~~~~~~~
	struct smf exMelSmf1 = createMelSmf(exMelody1,4);
	//~~~~~~~~test printSmf~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	printf("\n~~~\n~~~\n~~~\n");
	printf("\n~~~test printSmf~~~\n");
	printSmf(exMelSmf1);
	return 0;
	printMel(testIsoRhyMel1);
	printMel(testIsoRhyMel1);
}
