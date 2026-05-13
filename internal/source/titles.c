#include <ui.h>
#define VOWELS 5
#define CONSONANTS 21
#define OPTIONCOUNT 7
const char Vowels[VOWELS] = "aeiou";
const char Consonants[CONSONANTS] = "bcdfghjklmnpqrstvwxyz";
const bool Options[OPTIONCOUNT][8] = {
	{ false, true, false, false, true },
	{ true, false, false, true },
	{ true, true, false, true },
	{ false, true, false, false, true, true },
	{ true, false, true, false },
	{ false, true, false, true },
	{ false, true, true, false, true }
};
const int Lengths[OPTIONCOUNT] = { 5, 4, 4, 6, 4, 4, 5 };


void Reset_Title(char* Input, int Size) {
	Tick_State();
	int Chosen = State % OPTIONCOUNT;
	for (int C1 = 0; C1 < Lengths[Chosen]; C1++) {
		Tick_State();
		Input[C1] = (Options[Chosen][C1]) ? Vowels[State % VOWELS] : Consonants[State % CONSONANTS];
	}
	Input[0] = toupper(Input[0]);
	Input[Lengths[Chosen]] = '\0';
}