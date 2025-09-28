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

//si block tiene n espacios, piezas tienen pieza + n-1 espacios
#define PEON " P "
#define CABALLO " C "
#define TORRE " T " //pieza + espacio (2 caracteres)
#define ALFIL " A "
#define REY " R "
#define REINA " Q "

vector<vector<int>> board(8, vector<int>(8,0));

class Init;

void gotoxy(int x, int y){
	COORD coord={(SHORT)x, (SHORT)y };
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void print(const vector<vector<int>>& copy){
	for(int i=0; i<8; i++){
		gotoxy(28,8+i); //eje (x,y), x=izquierda o derecha, y=arriba o abajo
		for(int j=0; j<8; j++){
			//este es para el user
			if(copy[i][j]==7) cout<<MORADO<<PEON<<RESET;
			else if(copy[i][j]==8) cout<<MORADO<<REINA<<RESET;
			else if(copy[i][j]==9) cout<<MORADO<<REY<<RESET;
			else if(copy[i][j]==10) cout<<MORADO<<ALFIL<<RESET;
			else if(copy[i][j]==11) cout<<MORADO<<TORRE<<RESET; //es que se supone que son del mismo equipo
			else if(copy[i][j]==12) cout<<MORADO<<CABALLO<<RESET;

			//este es para la IA
			else if(copy[i][j]==1) cout<<VERDE<<PEON<<RESET;
			else if(copy[i][j]==6) cout<<VERDE<<REINA<<RESET;
			else if(copy[i][j]==5) cout<<VERDE<<REY<<RESET;
			else if(copy[i][j]==4) cout<<VERDE<<ALFIL<<RESET;
			else if(copy[i][j]==3) cout<<VERDE<<TORRE<<RESET; //es que se supone que son del mismo equipo
			else if(copy[i][j]==2) cout<<VERDE<<CABALLO<<RESET;

			//para pintar el tablero intercalado
			else if((i+j)%2==0) cout<<ROJO<<BLOCK<<RESET; //los rojos serian los negros
			//por lo tanto del mismo color
			else cout<<MAGENTA<<BLOCK<<RESET;
		}
		cout<<endl;
	}
}

//VERDE PEON=1, REINA=6, REY=5, ALFIL=4, TORRE=3, CABALLO=2
//MORADO PEON=7, REINA=8, REY=9, ALFIL=10, TORRE=11, CABALLO=12

//PEON solo está configurado hacia arriba, no hacia abajo
//CREO que tengo que crear otra clase para peon desde arriba hacia abajo
class Peon{
private:
	int x, y;
	bool firstTurn;
	bool green=true;
public:
	Peon(int X, int Y, bool bottom, bool green){
		this->x=X;
		this->y=Y;
		this->firstTurn=bottom;
		this->green=green;

		if(green) board[x][y]=1;
		else board[x][y]=7;
	}

	void execute(){
		vector<vector<int>> copy = board;

		int newX=x, newY=y;

		//RECONOCIMIENTO DEL EQUIPO CONTRARIO - Creo que asi con cada pieza
		int op_P=0, op_Ra=0, op_Re=0, op_Al=0, op_Ca=0, op_To=0;
		if(green){
			op_P=7;
			op_Ra=8;
			op_Re=9;
			op_Al=10;
			op_To=11;
			op_Ca=12;
		}else{
			op_P=1;
			op_Ra=2;
			op_Re=3;
			op_Al=4;
			op_To=5;
			op_Ca=6;
		}

		if(firstTurn && x-2>=0 && board[x-2][y]==0 &&
			board[x-1][y]==0){
			newX=x-2;
		}else if(x-1>=0 && (board[x-1][y]==0 || board[x-1][y]==op_P || 
			 board[x-1][y]==op_Ra || board[x-1][y]==op_Re || 
			 board[x-1][y]==op_Al || board[x-1][y]==op_Ca || 
			 board[x-1][y]==op_To)) newX=x-1;

		if(newX!=x){
			int id=copy[x][y];
			copy[x][y]=0;
			copy[newX][newY]=id;
			print(copy);
			board=copy;
			x=newX;
			firstTurn=false;
		}else print(copy);
	}

	//las demas funciones no tenian un return vacio en caso no tenga movimientos por los peones
	//encima de las demas piezas, eso hacia que no se imprimiese nada, asegurar de retornar
	//vacio si no tienen movimientos disponibles
};

class PeonDown{
private:
	int x, y;
	bool firstTurn;
	bool green=true;
public:
	PeonDown(int X, int Y, bool bottom, bool green){
		this->x=X;
		this->y=Y;
		this->green=green;
		this->firstTurn=bottom;

		if(green) board[x][y]=1;
		else board[x][y]=7;
	}

	void execute(){
		vector<vector<int>> copy = board;

		int newX=x, newY=y;

		//RECONOCIMIENTO DEL EQUIPO CONTRARIO - Creo que asi con cada pieza
		int op_P=0, op_Ra=0, op_Re=0, op_Al=0, op_Ca=0, op_To=0;
		if(green){
			op_P=7;
			op_Ra=8;
			op_Re=9;
			op_Al=10;
			op_To=11;
			op_Ca=12;
		}else{
			op_P=1;
			op_Ra=2;
			op_Re=3;
			op_Al=4;
			op_To=5;
			op_Ca=6;
		}

		//SIMPLEMENTE SE CAMBIA EL NEGATIVO POR EL POSITIVO
		if(firstTurn && x+2>=0 && board[x+2][y]==0 &&
			board[x+1][y]==0){
			newX=x+2;
		}else if(x+1>=0 && (board[x+1][y]==0 || board[x+1][y]==op_P || 
			 board[x+1][y]==op_Ra || board[x+1][y]==op_Re || 
			 board[x+1][y]==op_Al || board[x+1][y]==op_Ca || 
			 board[x+1][y]==op_To)) newX=x+1;

		if(newX!=x){
			int id=copy[x][y];
			copy[x][y]=0;
			copy[newX][newY]=id;
			print(copy);
			board=copy;
			x=newX;
			firstTurn=false;
		}else print(copy);
	}

	//las demas funciones no tenian un return vacio en caso no tenga movimientos por los peones
	//encima de las demas piezas, eso hacia que no se imprimiese nada, asegurar de retornar
	//vacio si no tienen movimientos disponibles
};

class Reina{
private:
	int x, y;
	bool green=true;

	vector<vector<int>> verify(int i, int j, const vector<vector<int>>& copy){
		//se mueve como rey, como alfil y como torre
		vector<vector<int>> coords;

		//RECONOCIMIENTO DEL ENEMIGO
		int op_P=0, op_Ra=0, op_Re=0, op_Al=0, op_Ca=0, op_To=0;
		if(green){
			op_P=7;
			op_Ra=8;
			op_Re=9;
			op_Al=10;
			op_To=11;
			op_Ca=12;
		}else{
			op_P=1;
			op_Ra=2;
			op_Re=3;
			op_Al=4;
			op_To=5;
			op_Ca=6;
		}

		int n=copy.size();
		
		//como torre
		for(int x=i-1; x>=0; x--){
			if(copy[x][j]==0 || copy[x][j]==op_P || 
			   copy[x][j]==op_Ra || copy[x][j]==op_Re || 
			   copy[x][j]==op_Al ||copy[x][j]==op_Ca || 
			   copy[x][j]==op_To) coords.push_back({x,j});
		}
		for(int x=i+1; x<8; x++){
			if(copy[x][j]==0 || copy[x][j]==op_P || 
			   copy[x][j]==op_Ra || copy[x][j]==op_Re || 
			   copy[x][j]==op_Al ||copy[x][j]==op_Ca || 
			   copy[x][j]==op_To) coords.push_back({x,j});
		}
		for(int y=j-1; y>=0; y--){
			if(copy[i][y]==0 || copy[i][y]==op_P || 
				copy[i][y]==op_Ra || copy[i][y]==op_Re ||
				copy[i][y]==op_Al || copy[i][y]==op_Ca || 
				copy[i][y]==op_To) coords.push_back({i,y});
		}
		for(int y=j+1; y<8; y++){
			if(copy[i][y]==0 || copy[i][y]==op_P || 
				copy[i][y]==op_Ra || copy[i][y]==op_Re ||
				copy[i][y]==op_Al || copy[i][y]==op_Ca || 
				copy[i][y]==op_To) coords.push_back({i,y});
		}

		//ahora como alfil
		vector<pair<int,int>> dirs={
			{-1,+1}, // ↗
			{+1,+1}, // ↘
			{+1,-1}, // ↙
			{-1,-1}  // ↖
		};

		for(auto [dx, dy]: dirs){
			int ni=i+dx;
			int nj=j+dy;

			while(ni>=0 && ni<n && nj>=0 && nj<n &&
				 (copy[ni][nj]==op_P || copy[ni][nj]==op_Ra || 
				  copy[ni][nj]==op_Re || copy[ni][nj]==op_Al ||
			      copy[ni][nj]==op_Ca || copy[ni][nj]==op_To || 
			      copy[ni][nj]==0)){ //AQUI VA EL RECONOCIMIENTO DEL ENEMIGO
				coords.push_back({ni,nj});
				ni+=dx;
				nj+=dy;
			}
		}

		//ahora como rey
		vector<int> x={-1,0,1,-1,1,-1,0,1};
		vector<int> y={-1,-1,-1,0,0,1,1,1};

		for(int k=0; k<8; k++){
			if(i+x[k]>=0 && i+x[k]<8 && j+y[k]>=0 && j+y[k]<8 &&
				(copy[i+x[k]][j+y[k]]==0 || copy[i+x[k]][j+y[k]]==op_P || 
					copy[i+x[k]][j+y[k]]==op_Ra || copy[i+x[k]][j+y[k]]==op_Re || 
					copy[i+x[k]][j+y[k]]==op_Al || copy[i+x[k]][j+y[k]]==op_Ca || 
					copy[i+x[k]][j+y[k]]==op_To)) coords.push_back({i+x[k],j+y[k]});
		}

		return coords;
	}

public:
	Reina(int X, int Y, bool green){
		this->x=X;
		this->y=Y;
		this->green=green;

		if(green) board[x][y]=6;
		else board[x][y]=8;
	}

	void execute(){
		vector<vector<int>> copy=board;

		int newX=0, newY=0;
		vector<vector<int>> coord=verify(x,y,copy);

		if(coord.empty()) return;

		int i=rand()%coord.size();
		newX=coord[i][0];
		newY=coord[i][1];

		int id=copy[x][y];
		copy[x][y]=0;
		copy[newX][newY]=id;

		print(copy);

		board=copy;
		x=newX;
		y=newY;
	}
};

class Rey{
private:
	//rey R 5
	int x, y;
	bool green=true;

	vector<vector<int>> verify(int i, int j, const vector<vector<int>>& copy){
		vector<vector<int>> coords;

		vector<int> x={-1,0,1,-1,1,-1,0,1};
		vector<int> y={-1,-1,-1,0,0,1,1,1};

		//RECONOCIMIENTO DEL ENEMIGO
		int op_P=0, op_Ra=0, op_Re=0, op_Al=0, op_Ca=0, op_To=0;
		if(green){
			op_P=7;
			op_Ra=8;
			op_Re=9;
			op_Al=10;
			op_To=11;
			op_Ca=12;
		}else{
			op_P=1;
			op_Ra=2;
			op_Re=3;
			op_Al=4;
			op_To=5;
			op_Ca=6;
		}


		for(int k=0; k<8; k++){  //P RA RE AL CA TO
			if(i+x[k]>=0 && i+x[k]<8 && j+y[k]>=0 && j+y[k]<8 &&
				(copy[i+x[k]][j+y[k]]==0 || copy[i+x[k]][j+y[k]]==op_P || 
					copy[i+x[k]][j+y[k]]==op_Ra || copy[i+x[k]][j+y[k]]==op_Re || 
					copy[i+x[k]][j+y[k]]==op_Al || copy[i+x[k]][j+y[k]]==op_Ca || 
					copy[i+x[k]][j+y[k]]==op_To)) coords.push_back({i+x[k],j+y[k]});
		}

		return coords;
	}

public:
	Rey(int X, int Y, bool green){
		this->x=X;
		this->y=Y;
		this->green=green;

		if(green) board[x][y]=5;
		else board[x][y]=9;
	}

	void execute(){
		vector<vector<int>> copy=board;

		int newX=0, newY=0;
		vector<vector<int>> coord=verify(x,y,copy);

		if(coord.empty()) return;

		int i=rand()%coord.size();
		newX=coord[i][0];
		newY=coord[i][1];

		int id=copy[x][y];
		copy[x][y]=0;
		copy[newX][newY]=id;

		print(copy);

		board=copy;
		x=newX;
		y=newY;
	}
};

class Alfil{
private:
	//alfil = A = 4
	int x, y;
	bool green=true;

	vector<vector<int>> verify(int i, int j, const vector<vector<int>>& copy){
		vector<vector<int>> coords;
		int n=copy.size();

		//RECONOCIMIENTO DEL ENEMIGO
		int op_P=0, op_Ra=0, op_Re=0, op_Al=0, op_Ca=0, op_To=0;
		if(green){
			op_P=7;
			op_Ra=8;
			op_Re=9;
			op_Al=10;
			op_To=11;
			op_Ca=12;
		}else{
			op_P=1;
			op_Ra=2;
			op_Re=3;
			op_Al=4;
			op_To=5;
			op_Ca=6;
		}

		vector<pair<int,int>> dirs={
			{-1,+1}, // ↗
			{+1,+1}, // ↘
			{+1,-1}, // ↙
			{-1,-1}  // ↖
		};

		for(auto [dx, dy]: dirs){
			int ni=i+dx;
			int nj=j+dy;

			while(ni>=0 && ni<n && nj>=0 && nj<n &&
				 (copy[ni][nj]==op_P || copy[ni][nj]==op_Ra || 
				  copy[ni][nj]==op_Re || copy[ni][nj]==op_Al ||
			      copy[ni][nj]==op_Ca || copy[ni][nj]==op_To || 
			      copy[ni][nj]==0)){ //AQUI VA EL RECONOCIMIENTO DEL ENEMIGO
				coords.push_back({ni,nj});
				ni+=dx;
				nj+=dy;
			}
		}

		return coords;
	}

public:
	Alfil(int X, int Y, bool green){
		this->x=X;
		this->y=Y;
		this->green=green;

		if(green) board[x][y]=4;
		else board[x][y]=10;
	}

	void execute(){
		vector<vector<int>> copy=board;

		int newX=0, newY=0;
		vector<vector<int>> coord=verify(x,y,copy);

		if(coord.empty()) return;

		int i=rand()%coord.size();
		newX=coord[i][0];
		newY=coord[i][1];

		int id=copy[x][y];
		copy[x][y]=0;
		copy[newX][newY]=id;

		print(copy);

		board=copy;
		x=newX;
		y=newY;
	}
};

class Caballo{
private:
	//caballo= C = 2
	int x, y;
	bool green=true;

	vector<vector<int>> verify(int i, int j, const vector<vector<int>>& copy){
		vector<vector<int>> coords;

		//RECONOCIMIENTO DEL ENEMIGO
		int op_P=0, op_Ra=0, op_Re=0, op_Al=0, op_Ca=0, op_To=0;
		if(green){
			op_P=7;
			op_Ra=8;
			op_Re=9;
			op_Al=10;
			op_To=11;
			op_Ca=12;
		}else{
			op_P=1;
			op_Ra=2;
			op_Re=3;
			op_Al=4;
			op_To=5;
			op_Ca=6;
		}

		//primera posicion | LA OTRA CONDICIONAL ES QUE NO ESTÉ OTRA PIEZA EN ESE LUGAR
		//LUEGO COMER SI LA PIEZA ES DEL BANDO ENEMIGO
		if(i-2>0 && j+1<copy.size() && (copy[i-2][j+1]==0 ||
		   copy[i-2][j+1]==op_P || copy[i-2][j+1]==op_Ra || copy[i-2][j+1]==op_Re ||
		   copy[i-2][j+1]==op_Al || copy[i-2][j+1]==op_To || copy[i-2][j+1]==op_Ca)) coords.push_back({i-2,j+1}); //primera

		if(i-1>0 && j+2<copy.size() && (copy[i-1][j+2]==0 ||
		   copy[i-1][j+2]==op_P || copy[i-1][j+2]==op_Ra || copy[i-1][j+2]==op_Re ||
		   copy[i-1][j+2]==op_Al || copy[i-1][j+2]==op_To || copy[i-1][j+2]==op_Ca)) coords.push_back({i-1, j+2}); //segunda
		
		if(i+1<copy.size() && j+2<copy.size() && (copy[i+1][j+2]==0 ||
		   copy[i+1][j+2]==op_P || copy[i+1][j+2]==op_Ra || copy[i+1][j+2]==op_Re ||
		   copy[i+1][j+2]==op_Al || copy[i+1][j+2]==op_To || copy[i+1][j+2]==op_Ca)) coords.push_back({i+1,j+2}); //tercera
		
		if(i+2<copy.size() && j+1<copy.size() && (copy[i+2][j+1]==0 ||
		   copy[i+2][j+1]==op_P || copy[i+2][j+1]==op_Ra || copy[i+2][j+1]==op_Re ||
		   copy[i+2][j+1]==op_Al || copy[i+2][j+1]==op_To || copy[i+2][j+1]==op_Ca)) coords.push_back({i+2, j+1}); //cuarta
		
		if(i+2<copy.size() && j-1>0 && (copy[i+2][j-1]==0 ||
		   copy[i+2][j-1]==op_P || copy[i+2][j-1]==op_Ra || copy[i+2][j-1]==op_Re ||
		   copy[i+2][j-1]==op_Al || copy[i+2][j-1]==op_To || copy[i+2][j-1]==op_Ca)) coords.push_back({i+2,j-1}); //quinta
		
		if(i+1<copy.size() && j-2>0 && (copy[i+1][j-2]==0 ||
		   copy[i+1][j-2]==op_P || copy[i+1][j-2]==op_Ra || copy[i+1][j-2]==op_Re ||
		   copy[i+1][j-2]==op_Al || copy[i+1][j-2]==op_To || copy[i+1][j-2]==op_Ca)) coords.push_back({i+1,j-2}); //sexta
		
		if(i-1>0 && j-2>0 && (copy[i-1][j-2]==0 ||
		   copy[i-1][j-2]==op_P || copy[i-1][j-2]==op_Ra || copy[i-1][j-2]==op_Re ||
		   copy[i-1][j-2]==op_Al || copy[i-1][j-2]==op_To || copy[i-1][j-2]==op_Ca)) coords.push_back({i-1,j-2}); //septima
		
		if(i-2>0 && j-1>0 && (copy[i-2][j-1]==0 ||
		   copy[i-2][j-1]==op_P || copy[i-2][j-1]==op_Ra || copy[i-2][j-1]==op_Re ||
		   copy[i-2][j-1]==op_Al || copy[i-2][j-1]==op_To || copy[i-2][j-1]==op_Ca)) coords.push_back({i-2,j-1}); //octava

		return coords;
	}

public:
	Caballo(int X, int Y, bool green){
		this->x=X;
		this->y=Y;
		this->green=green;

		if(green) board[x][y]=2;
		else board[x][y]=12;
	}

	void execute(){
		vector<vector<int>> copy=board;

		int newX=0, newY=0;
		vector<vector<int>> coord=verify(x,y,copy);

		if(coord.empty()) return;

		int i=rand()%coord.size();
		newX=coord[i][0];
		newY=coord[i][1];

		int id=copy[x][y];
		copy[x][y]=0;
		copy[newX][newY]=id;

		print(copy);

		board=copy;
		x=newX;
		y=newY;
	}
};

class Tower{
private:
	//Torre = T = 3
	int x, y;
	bool green=true;

	vector<vector<int>> verify(int i, int j, const vector<vector<int>>& copy){
		vector<vector<int>> coords;

		//RECONOCIMIENTO DEL ENEMIGO
		int op_P=0, op_Ra=0, op_Re=0, op_Al=0, op_Ca=0, op_To=0;
		if(green){
			op_P=7;
			op_Ra=8;
			op_Re=9;
			op_Al=10;
			op_To=11;
			op_Ca=12;
		}else{
			op_P=1;
			op_Ra=2;
			op_Re=3;
			op_Al=4;
			op_To=5;
			op_Ca=6;
		}
		
		//Arriba
		for(int x=i-1; x>=0; x--){
			if(copy[x][j]==0 || copy[x][j]==op_P || 
			   copy[x][j]==op_Ra || copy[x][j]==op_Re || 
			   copy[x][j]==op_Al ||copy[x][j]==op_Ca || 
			   copy[x][j]==op_To) coords.push_back({x,j});
		}

	    //Abajo
		for(int x=i+1; x<8; x++){
			if(copy[x][j]==0 || copy[x][j]==op_P || 
			   copy[x][j]==op_Ra || copy[x][j]==op_Re || 
			   copy[x][j]==op_Al ||copy[x][j]==op_Ca || 
			   copy[x][j]==op_To) coords.push_back({x,j});
		}

	    //Izquierda
		for(int y=j-1; y>=0; y--){
			if(copy[i][y]==0 || copy[i][y]==op_P || 
				copy[i][y]==op_Ra || copy[i][y]==op_Re ||
				copy[i][y]==op_Al || copy[i][y]==op_Ca || 
				copy[i][y]==op_To) coords.push_back({i,y});
		}

	    //Derecha
		for(int y=j+1; y<8; y++){
			if(copy[i][y]==0 || copy[i][y]==op_P || 
				copy[i][y]==op_Ra || copy[i][y]==op_Re ||
				copy[i][y]==op_Al || copy[i][y]==op_Ca || 
				copy[i][y]==op_To) coords.push_back({i,y});
		}

		return coords;
	}

public:
	Tower(int X, int Y, bool green){
		this->x=X;
		this->y=Y;
		this->green=green;

		if(green) board[x][y]=3;
		else board[x][y]=11;
	}

	void execute(){
		vector<vector<int>> copy=board;

		//primero de forma aleatoria
		int newX=0, newY=0;
		vector<vector<int>> coord=verify(x,y,copy); //coordenadas libres de obstaculo

		if(coord.empty()) return;

		int i=rand()%coord.size();
		newX=coord[i][0];
		newY=coord[i][1];

		int id=copy[x][y];
		copy[x][y]=0;
		copy[newX][newY]=id;

		print(copy);

		//me gustaria agregarle un mecanismo para que imprima de forma secuencial sus movimientos
		//ACTUALIZACION DE DATOS
		board=copy;
		x=newX;
		y=newY; //actualizacion de sus coordenadas
	}
};

class User{
public:
	string move;

	Tower one_t, two_t;
	Caballo one_c, two_c;
	Alfil one_a, two_a;
	Rey one_r;
	Reina one_q;
	vector<Peon> peones;

	User(): //y aqui seria false
	    one_t(0,0, false), two_t(0,7, false),
		one_c(0,1, false), two_c(0,6, false),
		one_a(0,2, false), two_a(0,5, false),
		one_r(0,3, false), one_q(0,4, false)
	{
		for(int i=0; i<8; i++){
		    peones.push_back(Peon(1,i,true, false));
	    }
	}

	void execute(){
		vector<string> code=divided(move);
		vector<vector<int>> copy=board;

		string pieza=code[0];
		string start=code[1];
		string destiny=code[2];

		int x=start[0]-'0';
		int y=start[1]-'0';

		int newX=destiny[0]-'0';
		int newY=destiny[1]-'0';

		if(pieza=="P"){
			copy[x][y]=0; //el antiguo
			copy[newX][newY]=7; //el moderno
		}else if(pieza=="T"){
			copy[x][y]=0; //el antiguo
			copy[newX][newY]=11; //el moderno
		}else if(pieza=="C"){
			copy[x][y]=0; //el antiguo
			copy[newX][newY]=12; //el moderno
		}else if(pieza=="A"){
			copy[x][y]=0; //el antiguo
			copy[newX][newY]=10; //el moderno
		}else if(pieza=="R"){
			copy[x][y]=0; //el antiguo
			copy[newX][newY]=9; //el moderno
		}else if(pieza=="Q"){
			copy[x][y]=0; //el antiguo
			copy[newX][newY]=8; //el moderno
		}

		board=copy;
	}

	vector<string> divided(string moves){
		vector<string> ans;
		stringstream ss(moves);
		string palabra;

		char delimitador=' ';
		while(getline(ss, palabra, delimitador)){
			ans.push_back(palabra);
		}
		return ans;
	}
};

class Init{ //EQUIPO VERDE IA
public:
	Tower one_t, two_t;
	Caballo one_c, two_c;
	Alfil one_a, two_a;
	Rey one_r;
	Reina one_q;
	vector<Peon> peones;

	Init(): //seria de ponerles a todos un diferencias para CIAN o VERDE
	    one_t(7,0,true), two_t(7,7,true),
		one_c(7,1,true), two_c(7,6,true),
		one_a(7,2,true), two_a(7,5,true),
		one_r(7,3,true), one_q(7,4,true)
	{
		for(int i=0; i<8; i++){
		    peones.push_back(Peon(6,i,true,true));
	    }
	}

	void execute(){
		//en total 16 piezas inicializadas
		int election=rand()%16+1;
		Sleep(250);
		system("cls");

		switch(election){
		case 1: one_t.execute(); break;
		case 2: two_t.execute(); break;
		case 3: one_c.execute(); break;
		case 4: two_c.execute(); break;
		case 5: one_a.execute(); break;
		case 6: two_a.execute(); break;
		case 7: one_r.execute(); break;
		case 8: one_q.execute(); break;
		case 9: peones[0].execute(); break;
		case 10: peones[1].execute(); break;
		case 11: peones[2].execute(); break;
		case 12: peones[3].execute(); break;
		case 13: peones[4].execute(); break;
		case 14: peones[5].execute(); break;
		case 15: peones[6].execute(); break;
		case 16: peones[7].execute(); break;
		}
	}
};

class countryIA{ //EQUIPO MORADO IA, no baja, necesita un peon hacia abajo
public:
	Tower one_t, two_t;
	Caballo one_c, two_c;
	Alfil one_a, two_a;
	Rey one_r;
	Reina one_q;
	vector<PeonDown> peones;

	countryIA(): //seria de ponerles a todos un diferencias para CIAN o VERDE
	    one_t(0,0,false), two_t(0,7,false),
		one_c(0,1,false), two_c(0,6,false),
		one_a(0,2,false), two_a(0,5,false),
		one_r(0,3,false), one_q(0,4,false)
	{
		for(int i=0; i<8; i++){
		    peones.push_back(PeonDown(1,i,true,false));
	    }
	}

	void execute(){
		//en total 16 piezas inicializadas
		int election=rand()%16+1;
		Sleep(250);
		system("cls");

		switch(election){
		case 1: one_t.execute(); break;
		case 2: two_t.execute(); break;
		case 3: one_c.execute(); break;
		case 4: two_c.execute(); break;
		case 5: one_a.execute(); break;
		case 6: two_a.execute(); break;
		case 7: one_r.execute(); break;
		case 8: one_q.execute(); break;
		case 9: peones[0].execute(); break;
		case 10: peones[1].execute(); break;
		case 11: peones[2].execute(); break;
		case 12: peones[3].execute(); break;
		case 13: peones[4].execute(); break;
		case 14: peones[5].execute(); break;
		case 15: peones[6].execute(); break;
		case 16: peones[7].execute(); break;
		}
	}
};

void IAs(){
	Init init;
	countryIA counter;

	bool turn=true;
	while(true){
		if(turn){
			init.execute(); turn=false;
		}else{
			counter.execute(); turn=true;
		}
	}
}

int main(){

	Init init;
	User user;

	gotoxy(28,5);
	cout<<CIAN<<" - W E L C O M E - T O -"<<RESET<<endl;
	gotoxy(25,6);
	cout<<CIAN<<" T H E - C Y B E R P U N K - C H E S S - "<<RESET;

	cout<<endl;
	cout<<endl;

	print(board);
	bool turn=true;

	while(true){
		if(turn){
			gotoxy(28,17);
			cout<<ROJO<<"Write your move: "<<RESET; //sintaxis: P 12 23
	        getline(cin, user.move);

	        string command=user.move;
	        if(command=="exit") system("exit");
	        else if(command=="auto") IAs();

			user.execute(); //por ahora que empieze ella primero
			turn=false;
		}
		else{
			init.execute(); //se debe modificar init.execute para que no ejecute su while eterno
			turn=true;
		}
	}

	return 0;
}