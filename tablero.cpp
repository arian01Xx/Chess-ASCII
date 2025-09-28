#include <iostream>
#include <windows.h>
#include <utility> //para pair
#include <cstdlib>
#include <string>
#include <vector>

using namespace std;

#define BLOCK "  " // dos espacios por casilla
#define TORRE "T " // pieza + espacio (2 caracteres)
#define PEON "P "
#define ROJO "\033[48;5;52m"
#define VERDE "\033[48;5;28m"
#define MAGENTA "\033[48;5;250m"
#define RESET "\033[0m"

vector<vector<int>> board(8, vector<int>(8,0));

void print(vector<vector<int>> copy){
	for(int i=0; i<8; i++){
		for(int j=0; j<8; j++){
			if(copy[i][j]==1) cout<<VERDE<<PEON<<RESET;
			else if(copy[i][j]==3) cout<<VERDE<<TORRE<<RESET;
			else if((i+j)%2==0) cout<<ROJO<<BLOCK<<RESET; //los rojos serian los negros
			else cout<<MAGENTA<<BLOCK<<RESET; //serian los blancos
		}
		cout<<endl;
	}
}

class Peon{
private:
	int x, y;
	bool firstTurn;
public:
	Peon(int X, int Y, bool bottom){
		this->x=X;
		this->y=Y;
		this->firstTurn=bottom;
		board[x][y]=1;
	}

	void execute(){
		vector<vector<int>> copy = board;

		int newX=x, newY=y;

		if(firstTurn && x-2>=0 && board[x-2][y]==0 &&
			board[x-1][y]==0){
			newX=x-2;
		}else if(x-1>=0 && board[x-1][y]==0) newX=x-1;

		if(newX!=x){
			copy[x][y]=0;
			copy[newX][newY]=1;
			print(copy);
			board=copy;
			x=newX;
			firstTurn=false;
		}else print(copy);
	}
};

int main(){
	/*board[5][1]=3;
	print(board);*/
	Peon p(6,0,true);

    while(true) {
        system("cls");
        p.execute();
        Sleep(500);
    }

	return 0;
}