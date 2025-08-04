#include <iostream>
#include <conio.h>
#include <Windows.h>
#include <MMsystem.h>

using namespace std ;
void sound (int n)
{
	if (n == 1)
	PlaySound("amir_mixdown(Rap).wav", NULL, SND_LOOP | SND_ASYNC); 
	else
	PlaySound("The Midnight - Shadows (instrumental).wav", NULL, SND_LOOP | SND_ASYNC); 

//E:\Uni\Computer Basics\Final Project\Snake project\Sounds
//PlaySound(TEXT("OFF") , NULL, SND_ALIAS) ;
//mciSendString("amir_mixdown.wav", NULL, 0, NULL);

//    PlaySound(TEXT("amir_mixdown.wav"), NULL, SND_FILENAME | SND_ASYNC);// - the correct code
//    PlaySound(TEXT("GameOver.wav"), NULL, SND_FILENAME | SND_ASYNC);// - the correct code
//    system("pause") ;
}
//BOOL PlaySound( LPCTSTR pszSound,     HMODULE hmod,     DWORD   fdwSound);