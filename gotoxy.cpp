#include <iostream>
#include <windows.h>

using namespace std;

//WORKS!!!!

void gotoxy(int x, int y){
	COORD coord={(SHORT)x, (SHORT)y };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void draw(int offsetx, int offsety, char board[2][2]){
	for(int i=0; i<2; i++){
		for(int j=0; j<2; j++){
			gotoxy(offsetx + i*2, offsety + j);
			cout<<"%c"<<board[i][j];
		}
		cout<<endl;
	}
}

int main(){

	char board[2][2]={
		{'R','N'},
		{'B','P'}
	};

	char board2[2][2];
	for(int i=0; i<2; i++){
		for(int j=0; j<2; j++){
			board2[i][j]='.';
		}
	}

	system("cls");
	draw(2,2,board);
	draw(25,2,board2);

	gotoxy(0,20);

	return 0;
}