#include <iostream>
#include <windows.h>
#include <utility> //para pair
#include <cstdlib>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

#define BLOCK "   " //tres espacios por casilla
#define ROSADO "\033[48;5;218m"
#define MORADO "\033[48;5;129m"
#define TURQUESA "\033[48;5;44m"
#define NEGRO "\033[48;5;0m"   // Negro
#define ROJO "\033[48;5;52m"    // Rojo
#define VERDE_2 "\033[48;5;2m"
#define VERDE "\033[48;5;28m"   // Verde
#define AMARILLO "\033[48;5;3m" // Amarillo
#define AZUL "\033[48;5;4m"    // Azul
#define MAGENTA "\033[48;5;250m" // Magenta
#define CIAN "\033[48;5;6m"    // Cian (Aqua)
#define BLANCO "\033[48;5;7m"  // Blanco
#define NARANJA "\033[48;5;202m" // Anaranjado Brillante
#define RESET "\033[0m"

#define DAMA " D "

vector<vector<int>> board(8, vector<int>(8,0));

void print(vector<vector<int>> copy){ //creo que le voy a poner el copy como entrada para eliminar el problema del salto de pantalla
	for(int i=0; i<8; i++){
		for(int j=0; j<8; j++){
			if(copy[i][j]==1) cout<<VERDE<<DAMA<<RESET;
			else if(copy[i][j]==2) cout<<CIAN<<DAMA<<RESET;
			else if((i+j)%2==0) cout<<ROJO<<BLOCK<<RESET;
			else cout<<MAGENTA<<BLOCK<<RESET;
		}
		cout<<endl;
	}
}

class Pieza{
private:
	int x, y;
	int myColor;
	int colorEnemy;  

	int xMiddle=-1, yMiddle=-1; //cuando el enemigo esta por ser comido

	vector<vector<int>> verify(int X, int Y, vector<vector<int>> map){
		vector<vector<int>> ans;

		vector<int> i={-1,1,-1,1}; //solo en las diagonales
		vector<int> j={-1,-1,1,1};
		
		for(int k=0; k<4; k++){
			int dx=i[k], dy=j[k];
            int nx=X+dx, ny=Y+dy;
            if(nx>=0 && nx<map.size() && ny>=0 && ny<map[0].size()){
            	if(map[nx][ny]==0){
            		ans.push_back({nx,ny});
                }else if(map[nx][ny]==colorEnemy){
                	int jumpX=nx+dx, jumpY=ny+dy;
                	if(jumpX>=0 && jumpX<map.size() && jumpY>=0 && jumpY<map[0].size() && map[jumpX][jumpY]==0){
                		xMiddle=nx; yMiddle=ny;
                		ans.push_back({jumpX,jumpY});
                	}
                }
            }
        }

		return ans;
	}

public:
	Pieza(int X, int Y, bool green){
		this->x=X;
		this->y=Y;
		int verde=1, cian=2;
		
		if(green){ //entonces la IA siempre será verde y el usuario cian
			board[x][y]=verde;
			this->myColor=verde;
			this->colorEnemy=cian;
		}else{
			board[x][y]=cian;
			this->myColor=cian;
			this->colorEnemy=verde;
		}
	}

	void execute(){
		int newX=0, newY=0;
		vector<vector<int>> copy=board;
		vector<vector<int>> coords=verify(x,y,board);
		if(coords.empty()) return;

		int election=rand()%coords.size();

		newX=coords[election][0];
		newY=coords[election][1];

		//ACTUALIZACION DE DATOS


		copy[x][y]=0;

		if(xMiddle!=-1 && yMiddle!=-1) copy[xMiddle][yMiddle]=0;

		copy[newX][newY]=myColor;
		x=newX;
		y=newY;

		print(copy);

		board=copy;
	}
};

class IA{
private:
	vector<Pieza> piezas; 
public:
	IA(){
		for(int i=0; i<3; i++){
			if(i%2!=0){ //si es impar
				vector<int> par={0,2,4,6,8};
				for(int j=0; j<5; j++){
					Pieza singular(i,par[j], true);
					piezas.emplace_back(singular);
				}
			}else{
				vector<int> impar={1,3,5,7};
				for(int j=0; j<4; j++){
					Pieza singular(i,impar[j], true);
					piezas.emplace_back(singular);
				}
			}
		}
	}

	void execute(){
		int election=rand()%piezas.size();
		piezas[election].execute();
	}
};

class User{
private:
	vector<Pieza> piezas; 
public:
	User(){  //int verde=1, cian=2; la IA es 1, user=2
		for(int i=5; i<8; i++){
			if(i%2!=0){ //si es impar
				vector<int> par={0,2,4,6,8};
				for(int j=0; j<5; j++){
					Pieza singular(i,par[j], false);
					piezas.emplace_back(singular);
				}
			}else{
				vector<int> impar={1,3,5,7};
				for(int j=0; j<4; j++){
					Pieza singular(i,impar[j], false);
					piezas.emplace_back(singular);
				}
			}
		}
	}

	//POR MIENTRAS LUEGO SE CAMBIA AL NORMAL
	void execute(){

		int election=rand()%piezas.size();
		piezas[election].execute();
	}
};

void clearConsole() {
    COORD topLeft = {0, 0};
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO screen;
    DWORD written;

    GetConsoleScreenBufferInfo(console, &screen);
    FillConsoleOutputCharacterA(
        console, ' ', screen.dwSize.X * screen.dwSize.Y, topLeft, &written
    );
    FillConsoleOutputAttribute(
        console, screen.wAttributes, screen.dwSize.X * screen.dwSize.Y, topLeft, &written
    );
    SetConsoleCursorPosition(console, topLeft);
}


int main(){
	
	IA ia;
	User user;

	while(true){

		ia.execute();
		Sleep(100);
		clearConsole();

		user.execute();
		Sleep(100);
		clearConsole();
	}

	return 0;
}