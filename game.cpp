//============================================================================
// Name        : .cpp
// Author      : Dr. Sibt Ul Hussain
// Version     :
// Copyright   : (c) Reserved
// Description : Basic 2D game...
//============================================================================
#ifndef RushHour_CPP_
#define RushHour_CPP_
#include "util.h"
#include <iostream>
#include<string>
#include <fstream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include<cmath> // for basic math functions such as cos, sin, sqrt
using namespace std;
class Position{
	int xcor;
	int ycor;

public:

	Position(){
		xcor = 0;
		ycor = 0;
	}
	Position(int x, int y){
		if((x >= 0 && x <= 1860) && (y >= 0 && y <= 1100)){
			xcor = x;
			ycor = y;
		}
		else{
			cout << "Going out of bounds!\n";
		}
	}
	void generaterandomposition(){
		xcor = GetRandInRange(0, 1860);
		ycor = GetRandInRange(0, 1100);
		PixeltoCell();
		// cout << xcor << '\n';
		// cout << ycor << '\n';
		// CelltoPixel();
	}
	void displayposition ()const{
		cout << "X: " << xcor << '\n';
		cout << "Y: " << ycor << '\n';
	}
	void incrementxcor(){
		if (xcor + 1 <= 1860){
			xcor++;
		}
	}
	void incrementycor(){
		if (ycor + 1 <= 1100){
			ycor++;
		}
	}
	void decrementxcor(){
		if (xcor - 1 >= 0){
			xcor--;
		}
	}
	void decrementycor(){
		if (ycor - 1 >= 0){
			ycor--;
		}
	}
	void setxcor(int x){
		if (x <= 1860 && x >= 0){
			xcor = x;
		}
		else{
			cout << "Out of bounds!\n";
		}
	}
	void setycor(int y){
		if (y <= 1100 && ycor >= 0){
			ycor = y;
		}
		else{
			cout << "Out of bounds!\n";
		}
	}
	int getxcor(){
		return xcor;
	}
	int getycor(){
		return ycor;
	}
	Position PixeltoCell(){
		int temp = xcor;
		xcor = (ycor - 70) / 60;
		ycor = temp / 60;
		if (xcor < 0 || ycor < 0 || (xcor > 15 || ycor > 30)){
			generaterandomposition();
		}
		// cout << xcor << '\n';
		// cout << ycor << '\n';
		return *this;
	}
	Position CelltoPixel(){
		int temp = xcor;
		xcor = ycor * 60;
		ycor = (temp * 60) + 70; 
		return *this;
	}
	Position operator ++(){
		if (xcor + 1 <= 1860 && ycor + 1 <= 1100){
			++xcor;
			++ycor;
		}
		else{
			cout << "Going out of bounds!\n";
		}
		return *this;
	}
	bool operator == (Position obj)const{
		if (obj.xcor == xcor && obj.ycor == ycor){
			return true;
		}
		else{
			return false;
		}
	}
	bool operator != (Position obj){
		return (!(obj == *this));
	}
	bool operator <= (Position obj){
		if (obj.getxcor() + 1 == xcor && obj.getycor() == ycor || obj.getxcor() - 1 == xcor && obj.getycor() == ycor || obj.getycor() + 1 == ycor && obj.getxcor() == xcor || obj.getycor() - 1 == ycor && obj.getxcor() == xcor){
			return true;
		}
		else{
			return false;
		}
	}

};

// class Obscar: public Obstacle{
// 	static int count_obscar;
// public:
// 	Obscar(){

// 	}
// 	Obscar(int x, int y){
// 		if (count_obscar < 4){
// 			obs_pos.setxcor(x);
// 			obs_pos.setycor(y);
// 			count_obscar++;
// 		}
// 		else{
// 			cout << "Obstacle Car limit is already max!\n";
// 		}
// 	}

// };
// int Obscar::count_obscar = 0;

// class Tree: public Obstacle{
// 	static int count_tree;
// };
// int Tree::count_tree = 0;

// class Passenger: public Obstacle{
// 	static int count_Passenger;
// };
// int Passenger::count_Passenger = 0;

// class Buildings: public Obstacle{
// 	static int count_buildings;
// };
// int Buildings::count_buildings = 0;

// class Box: public Obstacle{
// 	static int count_box;
// };
// int Box::count_box = 0;

// class Fuelstations: public Obstacle{
// 	static int count_fuelstations;
// };
// int Fuelstations::count_fuelstations = 0;

class Obstacle{

protected:

	string name;
	Position obs_pos;


public:

	Obstacle(){
		name = "";
	}
	virtual void displayobstacle() = 0;
	void setobsposition(Position p){
		obs_pos = p;
	}
	void setobstaclename(string s){
		if (s == "Tree" || s == "Passenger" || s == "Package" || s == "Building" || s == "Fuelstation" || s == "Car" || s == "Greenbox"){
			this->name = s;
		}
		else{
			cout << "Enter a valid name!\n";
		}
	}
	Position &getobsposition(){
		return obs_pos;
	}
	string getobstaclename()const{
		return name;
	}
	virtual bool getpackagepicked() = 0;
	virtual void setpackagepicked(bool con) = 0;
	virtual int &getspeed(){}
	// void setobstacletype(){
	// 	if (type == "Tree" || type == "Passenger" || type == "Box" || type == "Building" || )
	// }

	
};
class Tree: public Obstacle{

public:
	Tree(){
		setobstaclename("Tree");
	}

	// void displaytree()const{
	// 	// cout << "HELLO\n";
	// 	DrawLine(170, 300, 170, 350, 10, colors[BROWN]);
	// 	DrawTriangle(135, 340, 170, 400, 205, 340, colors[GREEN]);

	// }
	void displayobstacle(){
		// obs_pos.displayposition();
		obs_pos.CelltoPixel();
		obs_pos.setxcor(obs_pos.getxcor() + 30);
		obs_pos.setycor(obs_pos.getycor());
		DrawLine(obs_pos.getxcor(), obs_pos.getycor() + 20, obs_pos.getxcor(), obs_pos.getycor() + 40, 10, colors[BROWN]);
		DrawTriangle(obs_pos.getxcor(), obs_pos.getycor() + 60, obs_pos.getxcor() - 20, obs_pos.getycor() + 40, obs_pos.getxcor() + 20, obs_pos.getycor() + 40, colors[GREEN]);
		obs_pos.PixeltoCell();
		glutPostRedisplay();
		// obs_pos.displayposition();

	}
	bool getpackagepicked(){
		return false;
	}
	void setpackagepicked(bool con){
	}
};

class Driver{
	string drivertype;
	string name;
	int score;
	int jobscompleted;
	int wallet;

public:

	Driver(){
		drivertype = "";
		name = "";
		jobscompleted = 0;
		wallet = 0;
		score = 0;
	}
	Driver(string jobtype){
		this->drivertype = jobtype;
		jobscompleted = 0;
		name = "";
		wallet = 0;
		score = 0;
	}
	string getdrivertype()const{
		return drivertype;
	}
	int getjobscompleted()const{
		return jobscompleted;
	}
	int getwallet()const{
		return wallet;
	}
	int getscore()const{
		return score;
	}
	void setscore(int a){
		score = a;
	}
	void setdrivertype(string t){
		if ((t == "Taxi" || t == "Delivery")){
			drivertype = t;
		}
	}
	void setwallet(int a){
		if (a >= 0){
			wallet = a;
		}
		else{
			cout << "Enter a valid value to set wallet!\n";
		}
	}
	void setjobscompleted(int a){
		if (a > 0){
			jobscompleted = a;
		}
		else{
			cout << "Enter a valid value to set the jobs at!\n";
		}
	}
	void incrementscore(int a){
		score += a;
	}
	void incrementwallet(int a){
		wallet += a;
	}
	string getname(){
		return name;
	}
	void setname(string str){
		name = str;
	}
	Driver operator ~ (){
		if (drivertype == "Taxi"){
			drivertype = "Delivery";
		}
		else if (drivertype == "Delivery"){
			drivertype = "Taxi";
		}
		return *this;
	}
	Driver operator ++(){ // Increase the jobs completed by 1
		jobscompleted++;
		return *this;
	}
	Driver operator + (int a){ // Increase the wallet
		if (a > 0){
			wallet = wallet + a;
		}
		else{
			cout << "Enter a valid value to increase the wallet by!\n";
		}
		return *this;
	}
};
class Car{
	double fuel; 	
	Position car_pos;

public:

	Car(){
		fuel = 100;
		car_pos.setxcor(15);
		car_pos.setycor(0);
		
	}
	Car(Position pos){
		fuel = 100;
		car_pos = pos;
	}
	Car (string t, int x, int y): car_pos(x, y){
	}
	double getfuel(){
		return fuel;
	}
	void setfuel(double a){
		if (a > 0.0 && a <= 100.0){
			fuel = a; 
		}
		else{
			cout << "Invalid Fuel input!\n";
		}
	}
	Position &getcarposition(){
		return car_pos;
	}
	Car operator +(double a){ 
		if (fuel + a <= 100){
			fuel += a;
		}
		else{
			cout << "Cant increment the fuel by given amount!\n";
		}
		return *this; 
	}
	Car &operator -(double a){ 
		if (fuel - a >= 0){
			fuel -= a;
		}
		return *this; 
	}
	Car &operator ++ (){
		int a = 100 - fuel;
		fuel += a;
		return *this;
	}
	void displaycar(string type){
		// car_pos.displayposition();
		if (type == "Delivery"){
			car_pos.CelltoPixel();
			DrawSquare((car_pos.getxcor()) + 5, (car_pos.getycor()), 50, colors[RED]);
			DrawRectangle(car_pos.getxcor() + 5, car_pos.getycor() + 30, 50, 20, colors[GRAY]);
			DrawCircle(car_pos.getxcor() + 43, car_pos.getycor() + 34, 5, colors[BLACK]);
			DrawLine(car_pos.getxcor() + 5, car_pos.getycor() + 9, car_pos.getxcor() + 15, car_pos.getycor() + 9, 5, colors[YELLOW]);
			DrawLine(car_pos.getxcor() + 44, car_pos.getycor() + 9, car_pos.getxcor() + 54, car_pos.getycor() + 9, 5, colors[YELLOW]);
			DrawLine(car_pos.getxcor() + 13, car_pos.getycor(), car_pos.getxcor() + 13, car_pos.getycor() - 7, 10, colors[BLACK]);
			DrawLine(car_pos.getxcor() + 45, car_pos.getycor(), car_pos.getxcor() + 45, car_pos.getycor() - 7, 10, colors[BLACK]);
			// DrawRectangle(xI, yI + 25, xI + 30, yI - 965, colors[GRAY]);
			// DrawRectangle(10, 1075, 50, 15, colors[GRAY]);
			// DrawCircle(48, 1080, 5, colors[BLACK]);
			// DrawLine(10, 1075, 59, 1075, 3, colors[BLACK]);
			// DrawSquare(10, 1050, 8, colors[YELLOW]);
			// DrawSquare(51, 1050, 8, colors[YELLOW]);
			// DrawLine(20, 1033, 20, 1040, 10, colors[BLACK]);
			// DrawLine(50, 1033, 50, 1040, 10, colors[BLACK]);
			car_pos.PixeltoCell();
			// car_pos.displayposition();
		}
		else if (type == "Taxi"){
			car_pos.CelltoPixel();
			DrawSquare((car_pos.getxcor()) + 5, (car_pos.getycor()), 50, colors[YELLOW]);
			DrawRectangle(car_pos.getxcor() + 5, car_pos.getycor() + 30, 50, 20, colors[GRAY]);
			DrawCircle(car_pos.getxcor() + 43, car_pos.getycor() + 34, 5, colors[BLACK]);
			DrawLine(car_pos.getxcor() + 5, car_pos.getycor() + 9, car_pos.getxcor() + 15, car_pos.getycor() + 9, 5, colors[YELLOW]);
			DrawLine(car_pos.getxcor() + 44, car_pos.getycor() + 9, car_pos.getxcor() + 54, car_pos.getycor() + 9, 5, colors[YELLOW]);
			DrawLine(car_pos.getxcor() + 13, car_pos.getycor(), car_pos.getxcor() + 13, car_pos.getycor() - 7, 10, colors[BLACK]);
			DrawLine(car_pos.getxcor() + 45, car_pos.getycor(), car_pos.getxcor() + 45, car_pos.getycor() - 7, 10, colors[BLACK]);
			// DrawRectangle(xI, yI + 25, xI + 30, yI - 965, colors[GRAY]);
			// DrawRectangle(10, 1075, 50, 15, colors[GRAY]);
			// DrawCircle(48, 1080, 5, colors[BLACK]);
			// DrawLine(10, 1075, 59, 1075, 3, colors[BLACK]);
			// DrawSquare(10, 1050, 8, colors[YELLOW]);
			// DrawSquare(51, 1050, 8, colors[YELLOW]);
			// DrawLine(20, 1033, 20, 1040, 10, colors[BLACK]);
			// DrawLine(50, 1033, 50, 1040, 10, colors[BLACK]);
			car_pos.PixeltoCell();
			// car_pos.displayposition();			
		}
		glutPostRedisplay();		
	}				
};

class Passenger: public Obstacle{

	bool ispassengerpicked;

public:

	Passenger(){
		setobstaclename("Passenger");
		ispassengerpicked = false;
	}
	void displayobstacle(){
		if (!ispassengerpicked){
			obs_pos.CelltoPixel();
			obs_pos.setxcor(obs_pos.getxcor() + 30);
			obs_pos.setycor(obs_pos.getycor() + 30);
			DrawLine(obs_pos.getxcor(), obs_pos.getycor(),obs_pos.getxcor(), obs_pos.getycor() + 20, 2, colors[BLACK]);
			DrawLine(obs_pos.getxcor() - 10, obs_pos.getycor() - 10, obs_pos.getxcor(), obs_pos.getycor() + 4, 2, colors[BLACK]);
			DrawLine(obs_pos.getxcor() + 10, obs_pos.getycor() - 10, obs_pos.getxcor(), obs_pos.getycor() + 4, 2, colors[BLACK]);
			DrawLine(obs_pos.getxcor(), obs_pos.getycor() + 10, obs_pos.getxcor() - 10, obs_pos.getycor() + 4, 2, colors[BLACK]);
			DrawLine(obs_pos.getxcor(), obs_pos.getycor() + 10, obs_pos.getxcor() + 10, obs_pos.getycor() + 4, 2, colors[BLACK]);
			DrawCircle(obs_pos.getxcor(), obs_pos.getycor() + 20, 5, colors[BLUE]);		
			obs_pos.PixeltoCell();
			glutPostRedisplay();
		}
	}
	bool getpackagepicked(){
		return ispassengerpicked;
	}
	void setpackagepicked(bool con){
		ispassengerpicked = con;
	}
};

class Package: public Obstacle{

	bool ispackagepicked;

public:

	Package(){
		setobstaclename("Package");
		ispackagepicked = false;
	}
	void displayobstacle(){
		if (!ispackagepicked){
			// obs_pos.displayposition();
			obs_pos.CelltoPixel();
			obs_pos.setxcor(obs_pos.getxcor() + 10);
			obs_pos.setycor(obs_pos.getycor() + 10);
			DrawSquare(obs_pos.getxcor(), obs_pos.getycor(), 40, colors[BROWN]);
			DrawLine(obs_pos.getxcor() + 1, obs_pos.getycor() + 1, obs_pos.getxcor() + 39, obs_pos.getycor() + 39, 4, colors[GRAY]);
			DrawLine(obs_pos.getxcor() + 39, obs_pos.getycor() + 1, obs_pos.getxcor() + 1, obs_pos.getycor() + 39, 4, colors[GRAY]);
			obs_pos.PixeltoCell();
			glutPostRedisplay();
			// obs_pos.displayposition();
		}
	}
	bool getpackagepicked(){
		return ispackagepicked;
	}
	void setpackagepicked(bool con){
		ispackagepicked = con;
	}
};

class Fuelstation: public Obstacle{

public:

	Fuelstation(){
		setobstaclename("Fuelstation");
	}
	void displayobstacle(){
		obs_pos.CelltoPixel();
		obs_pos.setxcor(obs_pos.getxcor() + 15);
		obs_pos.setycor(obs_pos.getycor() + 15);
		DrawRectangle(obs_pos.getxcor(), obs_pos.getycor(), 30, 45, colors[RED]);
		obs_pos.PixeltoCell();
		glutPostRedisplay();
	}
	bool getpackagepicked(){
		return false;
	}
	void setpackagepicked(bool con){
	}
};
class Obstaclecar: public Obstacle{
	int speed;
public:

	Obstaclecar(){
		setobstaclename("Car");
		speed = 10000;
	}
	void displayobstacle(){
		obs_pos.CelltoPixel();
		obs_pos.setxcor(obs_pos.getxcor() + 5);
		DrawSquare(obs_pos.getxcor() + 12, obs_pos.getycor() + 20, 25, colors[BLUE]);
		DrawRectangle(obs_pos.getxcor(), obs_pos.getycor() + 10, 50, 20, colors[BLUE]);
		DrawLine(obs_pos.getxcor() + 5, obs_pos.getycor(), obs_pos.getxcor() + 10, obs_pos.getycor() + 10, 10, colors[BLACK]);
		DrawLine(obs_pos.getxcor() + 35, obs_pos.getycor(), obs_pos.getxcor() + 40, obs_pos.getycor() + 10, 10, colors[BLACK]);
		obs_pos.PixeltoCell();
		glutPostRedisplay();
	}
	int &getspeed(){
		return speed;
	}
	bool getpackagepicked(){
		return false;
	}
	void setpackagepicked(bool con){
	}
};
class Building: public Obstacle{

public:

	Building(){
		setobstaclename("Building");
	}
	void displayobstacle(){
		obs_pos.CelltoPixel();
		obs_pos.setxcor(obs_pos.getxcor());
		obs_pos.setycor(obs_pos.getycor());
		DrawSquare(obs_pos.getxcor(), obs_pos.getycor(), 60, colors[BLACK]);
		obs_pos.PixeltoCell();
		glutPostRedisplay();		
	}
	bool getpackagepicked(){
		return false;
	}
	void setpackagepicked(bool con){
	}
};
class Greenbox{
	Position box_pos;
	bool show;
public:

	Greenbox(){
		show = false;
	}
	void displaybox(){
		if (show){
			box_pos.CelltoPixel();
			DrawSquare(box_pos.getxcor(), box_pos.getycor(), 60, colors[GREEN]);
			box_pos.PixeltoCell();
			glutPostRedisplay();
		}
	}
	bool getboxpicked(){
		return show;
	}
	void setboxpicked(bool con){
		show = con;
	}	
	Position &getboxposition(){
		return box_pos;
	}
};

class Board{ 
	int width;
	int height;
	int time_left;
	Obstacle **obsptr;
	Greenbox tiles;
	Driver *drivercar;
	int currentobs;
	Car automobile;

public:

	Board(Driver *ptr){
		InitRandomizer();
		currentobs = 0;
		width = 1860;
		height = 1100;
		drivercar = ptr;
		time_left = 180;
		obsptr = new Obstacle *[140];
		for (int i = 0; i < 140; i++){
			if (i >= 0 && i < 110){
				obsptr[i] = new Building();
				currentobs++;
			}
			else if (i >= 110 && i < 113){
				obsptr[i] = new Fuelstation();
				currentobs++;
			}
			else if (i >= 113 && i < 116){
				obsptr[i] = new Package();
				currentobs++;
			}
			else if (i >= 116 && i < 119){
				obsptr[i] = new Passenger();
				currentobs++;
			}
			else if (i >= 119 && i < 123){
				obsptr[i] = new Tree();
				currentobs++;
			}
			else if (i >= 123 && i < 127){
				obsptr[i] = new Obstaclecar();
				currentobs++;
			} 
			else{
				obsptr[i] = NULL;
			}
		}
		checkposition();
	}
	void checkposition(){
		int count = 0;
		int temp_x = 0;
		int temp_y = 0;
		bool con_5 = true;
		bool con_3 = true;
		bool con_4 = true;
		bool con = false;
		bool con_2 = true;
		for (int i = 0; i < 127; i++){
			if (i >= 0 && i < 11){
				for (int j = 0; j < 10; j++, count++){
					if (i == 0){
						if(j == 0){
							temp_x = 13;
							temp_y = 30;
							obsptr[count]->getobsposition().setxcor(13);
							obsptr[count]->getobsposition().setycor(30);
						}
						else{
							obsptr[count]->getobsposition().setxcor(temp_x);
							obsptr[count]->getobsposition().setycor(--temp_y);
						}
					}
					else if (i == 1){
						if (j == 0){
							temp_x = 10;
							temp_y = 29;
							obsptr[count]->getobsposition().setxcor(10);
							obsptr[count]->getobsposition().setycor(29);
						}
						else{
							obsptr[count]->getobsposition().setxcor(--temp_x);
							obsptr[count]->getobsposition().setycor(temp_y);
						}
					}
					else if (i == 2){
						if (j == 0){
							temp_x = 12;
							temp_y = 18;
							obsptr[count]->getobsposition().setxcor(12);
							obsptr[count]->getobsposition().setycor(18);
						}
						else if (j <= 6){
							obsptr[count]->getobsposition().setxcor(--temp_x);
							obsptr[count]->getobsposition().setycor(temp_y);
						}	
						else{
							obsptr[count]->getobsposition().setxcor(temp_x);
							obsptr[count]->getobsposition().setycor(--temp_y);				
						}
					}
					else if (i == 3){
						if (j == 0){
							temp_x = 10;
							temp_y = 23;
							obsptr[count]->getobsposition().setxcor(10);
							obsptr[count]->getobsposition().setycor(23);
						}
						else if (j <= 7){
							obsptr[count]->getobsposition().setxcor(--temp_x);
							obsptr[count]->getobsposition().setycor(temp_y);
						}	
						else{
							if (con_3){
								temp_x += 3;
								con_3 = false;
							}
							obsptr[count]->getobsposition().setxcor(temp_x);
							obsptr[count]->getobsposition().setycor(++temp_y);				
						}						
					}
					else if (i == 4){
						if (j == 0){
							temp_x = 6;
							temp_y = 7;
							obsptr[count]->getobsposition().setxcor(6);
							obsptr[count]->getobsposition().setycor(7);
						}
						else if (j <= 3){
							obsptr[count]->getobsposition().setxcor(--temp_x);
							obsptr[count]->getobsposition().setycor(temp_y);
						}	
						else{
							obsptr[count]->getobsposition().setxcor(temp_x);
							obsptr[count]->getobsposition().setycor(--temp_y);				
						}						
					}
					else if (i == 5){
						if (j == 0){
							temp_x = 13;
							temp_y = 11;
							obsptr[count]->getobsposition().setxcor(13);
							obsptr[count]->getobsposition().setycor(11);
						}
						else if (j <= 4){
							obsptr[count]->getobsposition().setxcor(--temp_x);
							obsptr[count]->getobsposition().setycor(temp_y);
						}	
						else{
							if (con_4){
								temp_y++;
								con_4 = false;
							}
							if (j != 5){
								obsptr[count]->getobsposition().setxcor(++temp_x);
								obsptr[count]->getobsposition().setycor(temp_y);	
							}
							else{
								obsptr[count]->getobsposition().setxcor(temp_x);
								obsptr[count]->getobsposition().setycor(temp_y);								
							}			
						}						
					}	
					else if (i == 6){
						if (j == 0){
							temp_x = 4;
							temp_y = 18;
							obsptr[count]->getobsposition().setxcor(4);
							obsptr[count]->getobsposition().setycor(18);
						}
						else if (j <= 7){
							obsptr[count]->getobsposition().setxcor(temp_x);
							obsptr[count]->getobsposition().setycor(--temp_y);
						}	
						else{
							obsptr[count]->getobsposition().setxcor(--temp_x);
							obsptr[count]->getobsposition().setycor(temp_y);				
						}						
					}
					else if (i == 7){
						if (j == 0){
							temp_x = 1;
							temp_y = 26;
							obsptr[count]->getobsposition().setxcor(1);
							obsptr[count]->getobsposition().setycor(26);
						}
						else{
							obsptr[count]->getobsposition().setxcor(temp_x);
							obsptr[count]->getobsposition().setycor(--temp_y);
						}							
					}
					else if (i == 8){
						if (j == 0){
							temp_x = 6;
							temp_y = 2;
							obsptr[count]->getobsposition().setxcor(6);
							obsptr[count]->getobsposition().setycor(2);
						}
						else if (j <= 4){
							obsptr[count]->getobsposition().setxcor(++temp_x);
							obsptr[count]->getobsposition().setycor(temp_y);
						}	
						else if (j > 3 && j < 6){
							obsptr[count]->getobsposition().setxcor(temp_x);
							obsptr[count]->getobsposition().setycor(++temp_y);				
						}
						else if (j >= 6 && j < 10){
							obsptr[count]->getobsposition().setxcor(++temp_x);
							obsptr[count]->getobsposition().setycor(temp_y);							
						}						
					}	
					else if (i == 9){
						if (j == 0){
							temp_x = 13;
							temp_y = 7;
							obsptr[count]->getobsposition().setxcor(13);
							obsptr[count]->getobsposition().setycor(7);
						}
						else if (j <= 5){
							obsptr[count]->getobsposition().setxcor(--temp_x);
							obsptr[count]->getobsposition().setycor(temp_y);
						}	
						else if (j >= 6 && j <= 8){
							obsptr[count]->getobsposition().setxcor(temp_x);
							obsptr[count]->getobsposition().setycor(--temp_y);							
						}		
						else{
							obsptr[count]->getobsposition().setxcor(--temp_x);
							obsptr[count]->getobsposition().setycor(temp_y);								
						}				
					}
					else if (i == 10){
						if (j == 0){
							temp_x = 1;
							temp_y = 1;
							obsptr[count]->getobsposition().setxcor(1);
							obsptr[count]->getobsposition().setycor(1);
						}
						else if (j <= 8){
							obsptr[count]->getobsposition().setxcor(temp_x);
							obsptr[count]->getobsposition().setycor(++temp_y);
						}	
						else{
							obsptr[count]->getobsposition().setxcor(++temp_x);
							obsptr[count]->getobsposition().setycor(temp_y);							
						}						
					}							
				}
				temp_x = 0;
				temp_y = 0;
			}
			else{
				if(i == 11 && con_2 == true){
					i = count;
					con_2 = false;
				}
				if (con == false || con_5 == true){
					obsptr[count]->getobsposition().generaterandomposition();
				}
				// obsptr[i]->getobsposition().displayposition();
				con = false;
				con_5 = true;
				for (int j = 0; j < i; j++){
					if (obsptr[j]->getobsposition() == obsptr[i]->getobsposition()){
						// obsptr[j]->getobsposition().displayposition();
						// cout << "HELLO\n";
						obsptr[i]->getobsposition().generaterandomposition();
						con = true;
					}
					if (i >= 110 && (j >= 0 && j < 110) && con == false){
						if (obsptr[j]->getobsposition() <= obsptr[i]->getobsposition()){
							// obsptr[i]->getobsposition().generaterandomposition();
							con_5 = false;
						}
					}		
				}
				if (con || con_5){
					i--;
				}	
			}
		}
	}
	void moveObstaclecars(){
		bool con = false;
		bool movecon = false;
		int movement = 0;
		for (int i = 0; i < currentobs; i++){
			movecon = false;
			con = false;
			if (obsptr[i]->getobstaclename() == "Car"){
				while (movecon == false){
					con = false;
					movement = GetRandInRange(6, 9); // 6 = Right, 7 = Left, 8 = Up, 9 = Down
					if (movement == 6){
						obsptr[i]->getobsposition().incrementycor();
						for (int j = 0; j < currentobs; j++){
							if (j != i){
								if (obsptr[i]->getobsposition().getycor() <= 30){
									if (obsptr[i]->getobsposition() == obsptr[j]->getobsposition()){
										con = true;
										obsptr[i]->getobsposition().decrementycor();
									}
								}
								else{
									con = true;
									obsptr[i]->getobsposition().decrementycor();
								}
							}
						}
					}
					else if (movement == 7){
						obsptr[i]->getobsposition().decrementycor();
						for (int j = 0; j < currentobs; j++){
							if (j != i){
								if (obsptr[i]->getobsposition().getycor() >= 0){
									if (obsptr[i]->getobsposition() == obsptr[j]->getobsposition()){
										con = true;
										obsptr[i]->getobsposition().incrementycor();
									}
								}
								else{
									con = true;
									obsptr[i]->getobsposition().incrementycor();
								}
							}
						}						
					}
					else if (movement == 8){
						obsptr[i]->getobsposition().incrementxcor();
						for (int j = 0; j < currentobs; j++){
							if (j != i){
								if (obsptr[i]->getobsposition().getxcor() <= 15){
									if (obsptr[i]->getobsposition() == obsptr[j]->getobsposition()){
										con = true;
										obsptr[i]->getobsposition().decrementxcor();
									}
								}
								else{
									con = true;
									obsptr[i]->getobsposition().decrementxcor();
								}
							}
						}					
					}
					else if (movement == 9){
						obsptr[i]->getobsposition().decrementxcor();
						for (int j = 0; j < currentobs; j++){
							if (j != i){
								if (obsptr[i]->getobsposition().getxcor() >= 0){
									if (obsptr[i]->getobsposition() == obsptr[j]->getobsposition()){
										con = true;
										obsptr[i]->getobsposition().incrementxcor();
									}
								}
								else{
									con = true;
									obsptr[i]->getobsposition().incrementxcor();
								}
							}
						}
					}
					if (con == false){
						movecon = true;
					}
				}
			}
		}
	}
	void increasecars(){
		// cout << currentobs << '\n';

		if (currentobs + 1 < 140){
			obsptr[currentobs] = new Obstaclecar();
			obsptr[currentobs]->getobsposition().generaterandomposition();
			for (int i = 0; i < currentobs; i++){
				if (obsptr[currentobs]->getobsposition() == obsptr[i]->getobsposition()){
					obsptr[currentobs]->getobsposition().generaterandomposition();
					i = 0;
				}
			}
			currentobs++;
			for (int i = 123; i < currentobs; i++){
				obsptr[i]->getspeed() -= 100;
			}
		}
	}
	void displayboard(){
		int xtemp = 60;
		glClearColor(1/*Red Component*/, 1,	//148.0/255/*Green Component*/,
				1/*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
		glClear (GL_COLOR_BUFFER_BIT); //Update the colors
		DrawLine(0, 1030, 1860, 1030, 2, colors[BLACK]); // Space for displaying score = 70px
		DrawLine(0, 70, 1860, 70, 2, colors[BLACK]);
		for (int i = 1; i <= 31; i++){
			DrawLine (xtemp * i, 0, xtemp * i, 1100, 2, colors[BLACK]);
		}
		string str = ("Score = " + to_string(drivercar->getscore())); // Score
		DrawString(100, 1050, str , colors[BLACK]);	
		string str_3 = ("Wallet = " + to_string(drivercar->getwallet())); // Wallet
		DrawString(300, 1050, str_3, colors[BLACK]);
		string str_4 = ("JobsCompleted = " + to_string(drivercar->getjobscompleted())); // Jobs completed
		DrawString (1230, 1050, str_4, colors[BLACK]);
		string str_5 = ("Fuel Left: " + to_string(automobile.getfuel()));
		DrawString (1530, 1050, str_5, colors[BLACK]);
		string str_2 = ("Time Left: " + to_string(time_left)); //Time left
		DrawString(930, 1050, str_2, colors[BLACK]);
		if (drivercar->getdrivertype() == "Delivery"){
			for (int i = 116; i < 119; i++){
				obsptr[i]->setpackagepicked(1);
			}
		}	
		else if (drivercar->getdrivertype() == "Taxi"){
			for (int i = 113; i < 116; i++){
				obsptr[i]->setpackagepicked(1);
			}
		}
		for (int i = 0; i < currentobs; i++){
			obsptr[i]->displayobstacle();	
		}
		tiles.displaybox();
		DrawSquare (1800, 970, 60, colors[GRAY]);
		automobile.displaycar(drivercar->getdrivertype());
		glutPostRedisplay();

	}
	void changerole(int key){
		if (automobile.getcarposition().getxcor() == 15 && automobile.getcarposition().getycor() == 30){
			~(*drivercar); 
		}
		if (drivercar->getdrivertype() == "Taxi"){
			for (int i = 116; i < 119; i++){
				obsptr[i]->setpackagepicked(0);
			}
		}
		else if (drivercar->getdrivertype() == "Delivery"){
			for (int i = 113; i < 116; i++){
				obsptr[i]->setpackagepicked(0);
			}
		}
	}
	void moveAutomobile(int key){
		if (drivercar->getscore() >= 0 && automobile.getfuel() > 0 && time_left > 0){
			bool con_1 = true, con_2 = true, con_3 = true, con_4 = true;
			if (key == GLUT_KEY_LEFT){

				automobile.getcarposition().decrementycor();
				if (automobile.getcarposition().getycor() >= 0){
					for (int i = 0; i < currentobs; i++){
						if (automobile.getcarposition() == obsptr[i]->getobsposition() && obsptr[i]->getpackagepicked() == 0){
							automobile.getcarposition().incrementycor();
							if (drivercar->getdrivertype() == "Delivery"){
								Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
								Mix_Music*  bgMusic = Mix_LoadMUS ("Loud Crash Sound Effect.mp3");
								Mix_PlayMusic(bgMusic, 0);  
								SDL_Delay(3000);            
								Mix_HaltMusic();
								Mix_FreeMusic(bgMusic);
								Mix_CloseAudio();
								SDL_Quit();
								if ((obsptr[i]->getobstaclename() == "Tree" || obsptr[i]->getobstaclename() == "Package" || obsptr[i]->getobstaclename() == "Building" || obsptr[i]->getobstaclename() == "Fuelstation"))
									drivercar->setscore(drivercar->getscore() - 4);
								else if (obsptr[i]->getobstaclename() == "Passenger")
									drivercar->setscore(drivercar->getscore() - 8);
								else if (obsptr[i]->getobstaclename() == "Car")
									drivercar->setscore(drivercar->getscore() - 5);
							}
							else if (drivercar->getdrivertype() == "Taxi"){
								Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
								Mix_Music*  bgMusic = Mix_LoadMUS ("Loud Crash Sound Effect.mp3");
								Mix_PlayMusic(bgMusic, 0);  
								SDL_Delay(3000);            
								Mix_HaltMusic();
								Mix_FreeMusic(bgMusic);
								Mix_CloseAudio();
								SDL_Quit();
								if ((obsptr[i]->getobstaclename() == "Tree" || obsptr[i]->getobstaclename() == "Package" || obsptr[i]->getobstaclename() == "Building" || obsptr[i]->getobstaclename() == "Fuelstation"))
									drivercar->setscore(drivercar->getscore() - 2);
								else if (obsptr[i]->getobstaclename() == "Passenger")
									drivercar->setscore(drivercar->getscore() - 5);
								else if (obsptr[i]->getobstaclename() == "Car")
									drivercar->setscore(drivercar->getscore() - 3);
							}
						}

					}
				}
				else{
					automobile.getcarposition().incrementycor();		
				}
			}
			else if (key == GLUT_KEY_RIGHT){
				automobile.getcarposition().incrementycor();
				if (automobile.getcarposition().getycor() <= 30){
					for (int i = 0; i < currentobs; i++){
						if (automobile.getcarposition() == obsptr[i]->getobsposition() && obsptr[i]->getpackagepicked() == 0){
							automobile.getcarposition().decrementycor();
							if (drivercar->getdrivertype() == "Delivery"){
								Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
								Mix_Music*  bgMusic = Mix_LoadMUS ("Loud Crash Sound Effect.mp3");
								Mix_PlayMusic(bgMusic, 0);  
								SDL_Delay(3000);            
								Mix_HaltMusic();
								Mix_FreeMusic(bgMusic);
								Mix_CloseAudio();
								SDL_Quit();
								if ((obsptr[i]->getobstaclename() == "Tree" || obsptr[i]->getobstaclename() == "Package" || obsptr[i]->getobstaclename() == "Building" || obsptr[i]->getobstaclename() == "Fuelstation"))
									drivercar->setscore(drivercar->getscore() - 4);
								else if (obsptr[i]->getobstaclename() == "Passenger")
									drivercar->setscore(drivercar->getscore() - 8);
								else if (obsptr[i]->getobstaclename() == "Car")
									drivercar->setscore(drivercar->getscore() - 5);
							}
							else if (drivercar->getdrivertype() == "Taxi"){
								Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
								Mix_Music*  bgMusic = Mix_LoadMUS ("Loud Crash Sound Effect.mp3");
								Mix_PlayMusic(bgMusic, 0);  
								SDL_Delay(3000);            
								Mix_HaltMusic();
								Mix_FreeMusic(bgMusic);
								Mix_CloseAudio();
								SDL_Quit();
								if ((obsptr[i]->getobstaclename() == "Tree" || obsptr[i]->getobstaclename() == "Package" || obsptr[i]->getobstaclename() == "Building" || obsptr[i]->getobstaclename() == "Fuelstation"))
									drivercar->setscore(drivercar->getscore() - 2);
								else if (obsptr[i]->getobstaclename() == "Passenger")
									drivercar->setscore(drivercar->getscore() - 5);
								else if (obsptr[i]->getobstaclename() == "Car")
									drivercar->setscore(drivercar->getscore() - 3);
							}
						}
					}
				}
				else{
					automobile.getcarposition().decrementycor();	
				}
			}
			else if (key == GLUT_KEY_UP){
				automobile.getcarposition().incrementxcor();
				if (automobile.getcarposition().getxcor() <= 15){
					for (int i = 0; i < currentobs; i++){
						if (automobile.getcarposition() == obsptr[i]->getobsposition() && obsptr[i]->getpackagepicked() == 0){
							automobile.getcarposition().decrementxcor();
							if (drivercar->getdrivertype() == "Delivery"){
								Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
								Mix_Music*  bgMusic = Mix_LoadMUS ("Loud Crash Sound Effect.mp3");
								Mix_PlayMusic(bgMusic, 0);  
								SDL_Delay(3000);            
								Mix_HaltMusic();
								Mix_FreeMusic(bgMusic);
								Mix_CloseAudio();
								SDL_Quit();
								if ((obsptr[i]->getobstaclename() == "Tree" || obsptr[i]->getobstaclename() == "Package" || obsptr[i]->getobstaclename() == "Building" || obsptr[i]->getobstaclename() == "Fuelstation"))
									drivercar->setscore(drivercar->getscore() - 4);
								else if (obsptr[i]->getobstaclename() == "Passenger")
									drivercar->setscore(drivercar->getscore() - 8);
								else if (obsptr[i]->getobstaclename() == "Car")
									drivercar->setscore(drivercar->getscore() - 5);
							}
							else if (drivercar->getdrivertype() == "Taxi"){
								Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
								Mix_Music*  bgMusic = Mix_LoadMUS ("Loud Crash Sound Effect.mp3");
								Mix_PlayMusic(bgMusic, 0);  
								SDL_Delay(3000);            
								Mix_HaltMusic();
								Mix_FreeMusic(bgMusic);
								Mix_CloseAudio();
								SDL_Quit();
								if ((obsptr[i]->getobstaclename() == "Tree" || obsptr[i]->getobstaclename() == "Package" || obsptr[i]->getobstaclename() == "Building" || obsptr[i]->getobstaclename() == "Fuelstation"))
									drivercar->setscore(drivercar->getscore() - 2);
								else if (obsptr[i]->getobstaclename() == "Passenger")
									drivercar->setscore(drivercar->getscore() - 5);
								else if (obsptr[i]->getobstaclename() == "Car")
									drivercar->setscore(drivercar->getscore() - 3);
							}
						}
					}
				}
				else{
					automobile.getcarposition().decrementxcor();
				}
			}
			else if (key == GLUT_KEY_DOWN){
				automobile.getcarposition().decrementxcor();
				if (automobile.getcarposition().getxcor() >= 0){
					for (int i = 0; i < currentobs; i++){
						if (automobile.getcarposition() == obsptr[i]->getobsposition() && obsptr[i]->getpackagepicked() == 0){
							automobile.getcarposition().incrementxcor();
							if (drivercar->getdrivertype() == "Delivery"){
								Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
								Mix_Music*  bgMusic = Mix_LoadMUS ("Loud Crash Sound Effect.mp3");
								Mix_PlayMusic(bgMusic, 0);  
								SDL_Delay(3000);            
								Mix_HaltMusic();
								Mix_FreeMusic(bgMusic);
								Mix_CloseAudio();
								SDL_Quit();
								if ((obsptr[i]->getobstaclename() == "Tree" || obsptr[i]->getobstaclename() == "Package" || obsptr[i]->getobstaclename() == "Building" || obsptr[i]->getobstaclename() == "Fuelstation"))
									drivercar->setscore(drivercar->getscore() - 4);
								else if (obsptr[i]->getobstaclename() == "Passenger")
									drivercar->setscore(drivercar->getscore() - 8);
								else if (obsptr[i]->getobstaclename() == "Car")
									drivercar->setscore(drivercar->getscore() - 5);
							}
							else if (drivercar->getdrivertype() == "Taxi"){
								Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
								Mix_Music*  bgMusic = Mix_LoadMUS ("Loud Crash Sound Effect.mp3");
								Mix_PlayMusic(bgMusic, 0);  
								SDL_Delay(3000);            
								Mix_HaltMusic();
								Mix_FreeMusic(bgMusic);
								Mix_CloseAudio();
								SDL_Quit();
								if ((obsptr[i]->getobstaclename() == "Tree" || obsptr[i]->getobstaclename() == "Package" || obsptr[i]->getobstaclename() == "Building" || obsptr[i]->getobstaclename() == "Fuelstation"))
									drivercar->setscore(drivercar->getscore() - 2);
								else if (obsptr[i]->getobstaclename() == "Passenger")
									drivercar->setscore(drivercar->getscore() - 5);
								else if (obsptr[i]->getobstaclename() == "Car")
									drivercar->setscore(drivercar->getscore() - 3);
							}
						}
					}
				}
				else{
					automobile.getcarposition().incrementxcor();
				}
			}
			// automobile.displaycar();
			glutPostRedisplay();
		}
	}
	void checkpickup(){
		bool con = false;
		bool con_2 = false;
		bool con_5 = true;
		for (int i = 0; i < currentobs; i++){
			if (drivercar->getdrivertype() == "Delivery"){
				if (obsptr[i]->getpackagepicked() == 1){
					if (con_2 == false){
					Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
					Mix_Music*  bgMusic = Mix_LoadMUS ("Grand Theft Auto V  Item Pickup [Sound Effect].mp3");
					Mix_PlayMusic(bgMusic, 0);  
					SDL_Delay(1000);            
					Mix_HaltMusic();
					Mix_FreeMusic(bgMusic);
					Mix_CloseAudio();
					SDL_Quit();
						delete obsptr[i];
						obsptr[i] = new Package();
					}
					con_2 = true;
					if (con == false || con_5 == true){
						obsptr[i]->getobsposition().generaterandomposition();
					}
					con = false;
					con_5 = true;
					for (int j = 0; j < i; j++){
						if (obsptr[j]->getobsposition() == obsptr[i]->getobsposition()){
							// obsptr[j]->getobsposition().displayposition();
							// cout << "HELLO\n";
							obsptr[i]->getobsposition().generaterandomposition();
							con = true;
						}
						if (i >= 110 && (j >= 0 && j < 110) && con == false){
							if (obsptr[j]->getobsposition() <= obsptr[i]->getobsposition()){
								// obsptr[i]->getobsposition().generaterandomposition();
								con_5 = false;
							}
						}
					}
					if (con || con_5){
						i--;
					}
				}
			}
			else if (drivercar->getdrivertype() == "Taxi"){
				if (obsptr[i]->getpackagepicked() == 1 && (!(i >= 113 && i < 116))){
					if (con_2 == false){
					
					Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
					Mix_Music*  bgMusic = Mix_LoadMUS ("Grand Theft Auto V  Item Pickup [Sound Effect].mp3");
					Mix_PlayMusic(bgMusic, 0);  
					SDL_Delay(1000);            
					Mix_HaltMusic();
					Mix_FreeMusic(bgMusic);
					Mix_CloseAudio();
					SDL_Quit();
						delete obsptr[i];
						obsptr[i] = new Passenger();
					}
					con_2 = true;
					if (con == false || con_5 == true){
						obsptr[i]->getobsposition().generaterandomposition();
					}
					con = false;
					con_5 = true;
					for (int j = 0; j < i; j++){
						if (obsptr[j]->getobsposition() == obsptr[i]->getobsposition()){
							// obsptr[j]->getobsposition().displayposition();
							// cout << "HELLO\n";
							obsptr[i]->getobsposition().generaterandomposition();
							con = true;
						}
						if (i >= 110 && (j >= 0 && j < 110) && con == false){
							if (obsptr[j]->getobsposition() <= obsptr[i]->getobsposition()){
								// obsptr[i]->getobsposition().generaterandomposition();
								con_5 = false;
							}
						}
					}
					if (con || con_5){
						i--;
					}				
				}
			}
		}
	}
	void pickup(int key){
		if (key == 32 || key == 32){
			bool con = false;
			bool con_2 = true;
			bool con_3 = false;
			if (tiles.getboxpicked() == 0){
				for (int i = 0; i < currentobs; i++){
					if (obsptr[i]->getpackagepicked() == 0){
						if (drivercar->getdrivertype() == "Delivery"){
							if (obsptr[i]->getobstaclename() == "Package" && automobile.getcarposition() <= obsptr[i]->getobsposition()){
								obsptr[i]->setpackagepicked(1);
								checkpickup();
								tiles.setboxpicked(1);
								tiles.getboxposition().generaterandomposition();
								for (int i = 0; i < currentobs; i++){
									con = false;
									if (tiles.getboxposition() == obsptr[i]->getobsposition()){
										tiles.getboxposition().generaterandomposition();
										con = true;
									}
									if (con){
										i--;
									}
								}	
							}	
						}
						else if (drivercar->getdrivertype() == "Taxi"){
							if (obsptr[i]->getobstaclename() == "Passenger" && automobile.getcarposition() <= obsptr[i]->getobsposition()){
								obsptr[i]->setpackagepicked(1);
								checkpickup();
								tiles.setboxpicked(1);
								tiles.getboxposition().generaterandomposition();
								for (int i = 0; i < currentobs; i++){
									con = false;
									if (tiles.getboxposition() == obsptr[i]->getobsposition()){
										tiles.getboxposition().generaterandomposition();
										con = true;
									}
									if (con){
										i--;
									}
								}	
							}								
						}
					}
				}	
			}	
			else if (tiles.getboxpicked() == 1){
				if (automobile.getcarposition() == tiles.getboxposition() && drivercar->getdrivertype() == "Delivery"){
					Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
					Mix_Music*  bgMusic = Mix_LoadMUS ("Grand Theft Auto V  Item Pickup [Sound Effect].mp3");
					Mix_PlayMusic(bgMusic, 0);  
					SDL_Delay(1000);            
					Mix_HaltMusic();
					Mix_FreeMusic(bgMusic);
					Mix_CloseAudio();
					SDL_Quit();					
					tiles.setboxpicked(0);
					drivercar->incrementscore(20);
					(*drivercar) + 50;
					++(*drivercar);
					if (drivercar->getjobscompleted() % 2 == 0 && drivercar->getjobscompleted() != 0){
						increasecars();
					}
				}
				else if (automobile.getcarposition() == tiles.getboxposition() && drivercar->getdrivertype() == "Taxi"){
					Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
					Mix_Music*  bgMusic = Mix_LoadMUS ("Grand Theft Auto V  Item Pickup [Sound Effect].mp3");
					Mix_PlayMusic(bgMusic, 0);  
					SDL_Delay(1000);            
					Mix_HaltMusic();
					Mix_FreeMusic(bgMusic);
					Mix_CloseAudio();
					SDL_Quit();					
					tiles.setboxpicked(0);
					drivercar->incrementscore(10);
					(*drivercar) + 50;
					++(*drivercar);
					if (drivercar->getjobscompleted() % 2 == 0 && drivercar->getjobscompleted() != 0){
						increasecars();
					}
				}
			}	
		}
		if (key == 27){
			exit(1);
		}
		if (key == 'f' || key == 'F'){
			for (int i = 0; i < currentobs; i++){
				if (obsptr[i]->getobstaclename() == "Fuelstation" && automobile.getcarposition() <= obsptr[i]->getobsposition()){
					if (drivercar->getwallet() >= 40){
						++automobile;
						drivercar->setwallet(drivercar->getwallet() - 40);
					}
				}
			}
		}
	}
	int &gettimeleft(){
		return time_left;
	}
	void settimeleft(int t){
		time_left = t;
	}
	Car &getcar(){
		return automobile;
	}
	~Board(){
		for (int i = 0; i < 140; i++){
			if (obsptr[i] != NULL){
				delete obsptr[i];
			}
		}
	}
};
class LeaderBoard{
	struct Players{
		int scores[500];
		string names[500];
		Players(){

		}
	};
	Players people;
	int current;
	
public:

	LeaderBoard(){
		current = 0;
	}
	void helpersort(string str){
		people.scores[current] = (stoi(str));
	}
	void sortleaderboard(){
		int temp1;
		ifstream in;
		string str;
		string temp;
		string temp_2;
		in.open("LeaderBoard.txt");
		while (!in.eof()){
			getline(in, str);
			for (int i = 0; str[i] != '\0'; i++){
				if (str[i] != ' '){
					temp += str[i];
				}
				if (str[i] == ' '){
					helpersort(temp);
					temp = "";
				}
			}
			people.names[current] = temp;
			current++;
			temp = "";
		}
		if (current != 0){
			for (int i = 0; i < current - 1; i++){
				for (int j = 0; j < current - i - 1; j++){
					if (people.scores[j] < people.scores[j + 1]){
						temp1 = people.scores[j];
						temp_2 = people.names[j];
						people.scores[j] = people.scores[j + 1];
						people.names[j] = people.names[j + 1];
						people.scores[j + 1] = temp1;
						people.names[j + 1] = temp_2;
					}
				}
			}
		}
	}
	void displayleaderboard(){
		int temp_x1 = 600;
		int temp_y1 = 950;
		int temp_x2 = 1280;
		int temp_y2 = 950;
		glClearColor(1/*Red Component*/, 1,	//148.0/255/*Green Component*/,
				1/*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
		glClear (GL_COLOR_BUFFER_BIT); //Update the colors
		DrawString (600, 1000, "PLAYER NAMES", colors[BLACK]);
		DrawString (1250, 1000, "SCORES", colors[BLACK]);
		if (current != 0){
			for (int i = 0; i < 10; i++){
				DrawString(temp_x1, temp_y1, people.names[i], colors[BLACK]);
				temp_y1 -= 50;
				DrawString (temp_x2, temp_y2, to_string(people.scores[i]), colors[BLACK]);
				temp_y2 -= 50;
			}
		}
	}
};
class Menu{
	Board b;
	Driver d;
	LeaderBoard l;
	char option;


public:
	//string s = Select choice
	//b.automobile
	Menu(): b(&d){
		option = ' ';
	}
	void check_keyselection(int key){
		if (key == 'L' || key == 'l'){
			option = 'l';
		}
		else if (key == 'p' || key == 'P'){
			option = 'p';
		}
		else if (key == 't' || key == 'T'){
			d.setdrivertype("Taxi");
		}
		else if (key == 'D' || key == 'd'){
			d.setdrivertype("Delivery");
		}
	}
	void displayentities(){
		cout << "Driver name: " << d.getname() << '\n';
		cout << "Driver type: " << d.getdrivertype() << '\n';
	}
	void selectname(){
		static string name;
		cout << "Enter your name: ";
		cin >> name;
		d.setname(name);
		displayentities();
	}
	void displaywhite(){
		static bool con = false;
		if (!con){
			selectname();
			con = true;
		}	
	}
	void displayselect(){
		glClearColor(1/*Red Component*/, 1,	//148.0/255/*Green Component*/,
				1/*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
		glClear (GL_COLOR_BUFFER_BIT); //Update the colors
		DrawRectangle(0, 900, 1860, 200, colors[GRAY]);
		DrawRectangle(10, 985, 150, 50, colors[WHITE]);
		DrawRectangle(310, 985, 150, 50, colors[WHITE]);
		DrawRectangle(610, 985, 150, 50, colors[WHITE]);
		DrawString(855, 1000, "RUSH HOUR", colors[BLACK]);
		DrawRectangle(1080, 985, 150, 50, colors[WHITE]);
		DrawRectangle(1380, 985, 150, 50, colors[WHITE]);
		DrawRectangle(1700, 985, 150, 50, colors[WHITE]);
		DrawRectangle(710, 600, 450, 100, colors[GRAY]);
		DrawRectangle(710, 400, 450, 100, colors[GRAY]);	
		DrawString(825, 640, "PRESS T FOR TAXI", colors[BLACK]);
		DrawString(795, 440, "PRESS D FOR DELIVERY", colors[BLACK]);
	}
	void displaymenu(){
		static bool conbreak = false;
		static bool music = false;
		static bool music_2 = false;
		if (b.gettimeleft() > 0 && d.getscore() < 100 && d.getscore() >= 0 && b.getcar().getfuel() > 0){
			static bool con = false;
			if (option == ' '){ 
				// set the background color using function glClearColor.
				// to change the background play with the red, green and blue values below.
				// Note that r, g and b values must be in the range [0,1] where 0 means dim rid and 1 means pure red and so on.
				glClearColor(1/*Red Component*/, 1,	//148.0/255/*Green Component*/,
						1/*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
				glClear (GL_COLOR_BUFFER_BIT); //Update the colors
				DrawRectangle(0, 900, 1860, 200, colors[GRAY]);
				DrawRectangle(10, 985, 150, 50, colors[WHITE]);
				DrawRectangle(310, 985, 150, 50, colors[WHITE]);
				DrawRectangle(610, 985, 150, 50, colors[WHITE]);
				DrawString(855, 1000, "RUSH HOUR", colors[BLACK]);
				DrawRectangle(1080, 985, 150, 50, colors[WHITE]);
				DrawRectangle(1380, 985, 150, 50, colors[WHITE]);
				DrawRectangle(1700, 985, 150, 50, colors[WHITE]);
				DrawRectangle(710, 600, 450, 100, colors[GRAY]);
				DrawRectangle(710, 400, 450, 100, colors[GRAY]);
				DrawRectangle(0, 0, 1860, 200, colors[GRAY]);
				DrawString(825, 640, "PRESS P TO PLAY", colors[BLACK]);
				DrawString(770, 440, "PRESS L FOR LEADERBOARD", colors[BLACK]);
			}
			else if (option == 'l'){
				if (con == false){
					l.sortleaderboard();
					con = true;
				}
				l.displayleaderboard();
			}
			else if (option == 'p'){
				if (d.getdrivertype() == ""){
					displayselect();
				}
				else{
					if (d.getname() == ""){
						displaywhite();
					}
					else{
						if (!music){
							Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
							Mix_Music*  bgMusic = Mix_LoadMUS ("Game Start - Sound Effect.mp3");
							Mix_PlayMusic(bgMusic, 0);  
							SDL_Delay(3000);            
							Mix_HaltMusic();
							Mix_FreeMusic(bgMusic);
							Mix_CloseAudio();
							SDL_Quit();
							music = true;
						}
						b.displayboard();
					}
				}			
			}
			//Red Square
			// DrawSquare(400, 20, 40, colors[RED]);
			
			// //Green Square
			// DrawSquare( 250 , 250 ,20,colors[GREEN]); 
			
			//Display Score
			// DrawString( 50, 800, "Score=0", colors[MISTY_ROSE]);
			
			// Trianlge Vertices v1(300,50) , v2(500,50) , v3(400,250)
			// DrawTriangle( 300, 450 , 340, 450 , 320 , 490, colors[MISTY_ROSE] ); 		

			//DrawLine(int x1, int y1, int x2, int y2, int lwidth, float *color)
			// DrawLine( 75 , 0 ,  75 , 1100 , 2 , colors[BLACK] );	
			// DrawLine( 150 , 0 ,  150 , 1100 , 2 , colors[BLACK] );
			// DrawLine( 225 , 0 ,  225 , 1100 , 2 , colors[BLACK] );
			// DrawLine( 300 , 0 ,  300 , 1100 , 2 , colors[BLACK] );
			// DrawLine( 375 , 0 ,  375 , 1100 , 2 , colors[BLACK] );
			// DrawLine( 450 , 0 ,  450 , 1100 , 2 , colors[BLACK] );
			// DrawLine( 525 , 0 ,  525 , 1100 , 2 , colors[BLACK] );
			// DrawLine( 600 , 0 ,  600 , 1100 , 2 , colors[BLACK] );	
			// DrawLine( 675 , 0 ,  675 , 1100 , 2 , colors[BLACK] );	
			// DrawLine( 750 , 0 ,  750 , 1100 , 2 , colors[BLACK] );	
			// DrawLine( 825 , 0 ,  825 , 1100 , 2 , colors[BLACK] );	
			// DrawLine( 900 , 0 ,  900 , 1100 , 2 , colors[BLACK] );	
			// DrawLine( 975 , 0 ,  975 , 1100 , 2 , colors[BLACK] );	
			// DrawLine( 1050 , 0 ,  1050 , 1100 , 2 , colors[BLACK] );	
			// DrawLine( 1125 , 0 ,  1125 , 1100 , 2 , colors[BLACK] );
			// DrawLine( 1200 , 0 ,  1200 , 1100 , 2 , colors[BLACK] );
			// DrawLine( 1275 , 0 ,  1275 , 1100 , 2 , colors[BLACK] );
			// DrawLine( 1350 , 0 ,  1350 , 1100 , 2 , colors[BLACK] );
			// DrawLine( 1425 , 0 ,  1425 , 1100 , 2 , colors[BLACK] );
			// DrawLine( 1500 , 0 ,  1500 , 1100 , 2 , colors[BLACK] );
			// DrawLine( 1575 , 0 ,  1575 , 1100 , 2 , colors[BLACK] );	
			// DrawLine( 1650 , 0 ,  1650 , 1100 , 2 , colors[BLACK] );	
			// DrawLine( 1725 , 0 ,  1725 , 1100 , 2 , colors[BLACK] );	
			// DrawLine( 1800 , 0 ,  1800 , 1100 , 2 , colors[BLACK] );			
			// DrawCircle(50,670,10,colors[RED]);
			// DrawCircle(70,670,10,colors[RED]);
			// DrawCircle(90,670,10,colors[RED]);
			// DrawRoundRect(500,200,50,100,colors[DARK_SEA_GREEN],70);
			// DrawRoundRect(100,200,100,50,colors[DARK_OLIVE_GREEN],20);	
			// DrawRoundRect(100,100,50,100,colors[DARK_OLIVE_GREEN],30);
			// DrawRoundRect(200,100,100,50,colors[LIME_GREEN],40);
			// DrawRoundRect(350,100,100,50,colors[LIME_GREEN],20);
			// b.displayboard();
		}
		else if (d.getscore() < 0 || b.getcar().getfuel() <= 0 || b.gettimeleft() <= 0){
			if (!music_2){
				Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
				Mix_Music*  bgMusic = Mix_LoadMUS ("Game Start - Sound Effect.mp3");
				Mix_PlayMusic(bgMusic, 0);  
				SDL_Delay(3000);            
				Mix_HaltMusic();
				Mix_FreeMusic(bgMusic);
				Mix_CloseAudio();
				SDL_Quit();
				music_2 = true;
			}
			if (conbreak == false){
				ofstream out;
				out.open("LeaderBoard.txt", ios::app);
				out << endl << d.getscore() << " " << d.getname();
				out.close();
				conbreak = true;
			}
			glClearColor(1/*Red Component*/, 1,	//148.0/255/*Green Component*/,
					1/*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
			glClear (GL_COLOR_BUFFER_BIT); //Update the colors	
			DrawString(800, 600, "GAME OVER!", colors[RED]);
			DrawString(800, 550, "Score = " + to_string(d.getscore()), colors[BLACK]);	
			DrawString (800, 500, "Jobs Completed = " + to_string(d.getjobscompleted()), colors[BLACK]);	
		}
		else if (d.getscore() >= 100){
			if (!music_2){
				Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
				Mix_Music*  bgMusic = Mix_LoadMUS ("Game Start - Sound Effect.mp3");
				Mix_PlayMusic(bgMusic, 0);  
				SDL_Delay(3000);            
				Mix_HaltMusic();
				Mix_FreeMusic(bgMusic);
				Mix_CloseAudio();
				SDL_Quit();
				music_2 = true;
			}
			if (conbreak == false){
				ofstream out;
				out.open("LeaderBoard.txt", ios::app);
				out << endl << d.getscore() << " " << d.getname();
				out.close();
				conbreak = true;
			}
			glClearColor(1/*Red Component*/, 1,	//148.0/255/*Green Component*/,
					1/*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
			glClear (GL_COLOR_BUFFER_BIT); //Update the colors	
			DrawString(800, 600, "YOU WIN!", colors[RED]);
			DrawString(800, 550, "Score = " + to_string(d.getscore()), colors[BLACK]);	
			DrawString (800, 500, "Jobs Completed = " + to_string(d.getjobscompleted()), colors[BLACK]);			
		}
		glutPostRedisplay();
		glutSwapBuffers(); // do not modify this line..
	}
	Board &getboard(){
		return b;
	}
	Driver &getmenudriver(){
		return d;
	}
};

Menu m;
// seed the random numbers generator by current time (see the documentation of srand for further help)...

/* Function sets canvas size (drawing area) in pixels...
 *  that is what dimensions (x and y) your game will have
 *  Note that the bottom-left coordinate has value (0,0) and top-right coordinate has value (width-1,height-1)
 * */
void SetCanvasSize(int width, int height) {
	glMatrixMode (GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0, width, 0, height, -1, 1); // set the screen size to given width and height.
	glMatrixMode (GL_MODELVIEW);
	glLoadIdentity();
}


// int xI = 7, yI = 1040;

// void drawCar() {
// 	DrawSquare(xI, yI, 60, colors[RED]);
// 	glutPostRedisplay();
// }


// bool flag = true;
void moveCar() {
	
	// if (xI > 10 && flag) {
	// 	xI -= 10;
	// 	cout << "going left";
	// 	if(xI < 100)
			
	// 		flag = false;

	// }
	// else if (xI < 1010 && !flag) {
	// 	cout << "go right";
	// 	xI += 10;
	// 	if (xI > 900)
	// 		flag = true;
	// }
}

/*
 * Main Canvas drawing function.
 * */

void GameDisplay()/**/{
	m.displaymenu();
	// // set the background color using function glClearColor.
	// // to change the background play with the red, green and blue values below.
	// // Note that r, g and b values must be in the range [0,1] where 0 means dim rid and 1 means pure red and so on.

	// glClearColor(1/*Red Component*/, 1,	//148.0/255/*Green Component*/,
	// 		1/*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
	// glClear (GL_COLOR_BUFFER_BIT); //Update the colors
	// //Red Square
	// // DrawSquare(400, 20, 40, colors[RED]);
	
	// // //Green Square
	// // DrawSquare( 250 , 250 ,20,colors[GREEN]); 
	
	// //Display Score
	// // DrawString( 50, 800, "Score=0", colors[MISTY_ROSE]);
	
	// // Trianlge Vertices v1(300,50) , v2(500,50) , v3(400,250)
	// // DrawTriangle( 300, 450 , 340, 450 , 320 , 490, colors[MISTY_ROSE] ); 
	


	// //DrawLine(int x1, int y1, int x2, int y2, int lwidth, float *color)
	// DrawLine( 75 , 0 ,  75 , 1100 , 2 , colors[BLACK] );	
	// DrawLine( 150 , 0 ,  150 , 1100 , 2 , colors[BLACK] );
	// DrawLine( 225 , 0 ,  225 , 1100 , 2 , colors[BLACK] );
	// DrawLine( 300 , 0 ,  300 , 1100 , 2 , colors[BLACK] );
	// DrawLine( 375 , 0 ,  375 , 1100 , 2 , colors[BLACK] );
	// DrawLine( 450 , 0 ,  450 , 1100 , 2 , colors[BLACK] );
	// DrawLine( 525 , 0 ,  525 , 1100 , 2 , colors[BLACK] );
	// DrawLine( 600 , 0 ,  600 , 1100 , 2 , colors[BLACK] );	
	// DrawLine( 675 , 0 ,  675 , 1100 , 2 , colors[BLACK] );	
	// DrawLine( 750 , 0 ,  750 , 1100 , 2 , colors[BLACK] );	
	// DrawLine( 825 , 0 ,  825 , 1100 , 2 , colors[BLACK] );	
	// DrawLine( 900 , 0 ,  900 , 1100 , 2 , colors[BLACK] );	
	// DrawLine( 975 , 0 ,  975 , 1100 , 2 , colors[BLACK] );	
	// DrawLine( 1050 , 0 ,  1050 , 1100 , 2 , colors[BLACK] );	
	// DrawLine( 1125 , 0 ,  1125 , 1100 , 2 , colors[BLACK] );
	// DrawLine( 1200 , 0 ,  1200 , 1100 , 2 , colors[BLACK] );
	// DrawLine( 1275 , 0 ,  1275 , 1100 , 2 , colors[BLACK] );
	// DrawLine( 1350 , 0 ,  1350 , 1100 , 2 , colors[BLACK] );
	// DrawLine( 1425 , 0 ,  1425 , 1100 , 2 , colors[BLACK] );
	// DrawLine( 1500 , 0 ,  1500 , 1100 , 2 , colors[BLACK] );
	// DrawLine( 1575 , 0 ,  1575 , 1100 , 2 , colors[BLACK] );	
	// DrawLine( 1650 , 0 ,  1650 , 1100 , 2 , colors[BLACK] );	
	// DrawLine( 1725 , 0 ,  1725 , 1100 , 2 , colors[BLACK] );	
	// DrawLine( 1800 , 0 ,  1800 , 1100 , 2 , colors[BLACK] );			
	// // DrawCircle(50,670,10,colors[RED]);
	// // DrawCircle(70,670,10,colors[RED]);
	// // DrawCircle(90,670,10,colors[RED]);
	// // DrawRoundRect(500,200,50,100,colors[DARK_SEA_GREEN],70);
	// // DrawRoundRect(100,200,100,50,colors[DARK_OLIVE_GREEN],20);	
	// // DrawRoundRect(100,100,50,100,colors[DARK_OLIVE_GREEN],30);
	// // DrawRoundRect(200,100,100,50,colors[LIME_GREEN],40);
	// // DrawRoundRect(350,100,100,50,colors[LIME_GREEN],20);
	
	// drawCar();
	// glutSwapBuffers(); // do not modify this line..

}



/*This function is called (automatically) whenever any non-printable key (such as up-arrow, down-arraw)
 * is pressed from the keyboard
 *
 * You will have to add the necessary code here when the arrow keys are pressed or any other key is pressed...
 *
 * This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
 * program coordinates of mouse pointer when key was pressed.
 *
 * */

void NonPrintableKeys(int key, int x, int y) {
	m.getboard().moveAutomobile(key);

	/* This function calls the Display function to redo the drawing. Whenever you need to redraw just call
	 * this function*/

	glutPostRedisplay();

}

/*This function is called (automatically) whenever any printable key (such as x,b, enter, etc.)
 * is pressed from the keyboard
 * This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
 * program coordinates of mouse pointer when key was pressed.
 * */
void PrintableKeys(unsigned char key, int x, int y) {
	if (key == 'l' || key == 'L' || key == 'P' || key == 'p' || key == 't' || key == 'T' || key == 'd' || key == 'D'){
		m.check_keyselection(key);
	}
	else if (key == 'C' || key == 'c'){
		m.getboard().changerole(key);
	}
	else{
		m.getboard().pickup(key);
	}
	// if (key == 27/* Escape key ASCII*/) {
	// 	exit(1); // exit the program when escape key is pressed.
	// }

	// if (key == 'b' || key == 'B') //Key for placing the bomb
	// 		{
	// 	//do something if b is pressed
	// 	cout << "b pressed" << endl;

	// }
	glutPostRedisplay();
}



/*
 * This function is called after every 1000.0/FPS milliseconds
 * (FPS is defined on in the beginning).
 * You can use this function to animate objects and control the
 * speed of different moving objects by varying the constant FPS.
 *
 * */
void Timer(int k) {
	// implement your functionality here
	// moveCar();
	static int time_count = 0;
	time_count += 50;
	if (m.getmenudriver().getname() != ""){
		if (m.getboard().gettimeleft() > 0){
			m.getboard().gettimeleft() -= 0.1;
			// glutPostRedisplay();
		}
		if (m.getboard().getcar().getfuel() > 0){
			(m.getboard().getcar()) - 2.5;
		}
		m.getboard().moveObstaclecars();
	}


	// once again we tell the library to call our Timer function after next 1000/FPS
	glutTimerFunc(1000, Timer, 0);
}

/*This function is called (automatically) whenever your mouse moves witin inside the game window
 *
 * You will have to add the necessary code here for finding the direction of shooting
 *
 * This function has two arguments: x & y that tells the coordinate of current position of move mouse
 *
 * */
void MousePressedAndMoved(int x, int y) {
	cout << x << " " << y << endl;
	glutPostRedisplay();
}
void MouseMoved(int x, int y) {
	//cout << x << " " << y << endl;
	glutPostRedisplay();
}

/*This function is called (automatically) whenever your mouse button is clicked witin inside the game window
 *
 * You will have to add the necessary code here for shooting, etc.
 *
 * This function has four arguments: button (Left, Middle or Right), state (button is pressed or released),
 * x & y that tells the coordinate of current position of move mouse
 *
 * */
void MouseClicked(int button, int state, int x, int y) {

	if (button == GLUT_LEFT_BUTTON) // dealing only with left button
			{
		cout << GLUT_DOWN << " " << GLUT_UP << endl;

	} else if (button == GLUT_RIGHT_BUTTON) // dealing with right button
			{
			cout<<"Right Button Pressed"<<endl;

	}
	glutPostRedisplay();
}
/*
 * our gateway main function
 * */
int main(int argc, char*argv[]) {
	int width = 1860, height = 1100; // i have set my window size to be 800 x 600

	// InitRandomizer(); // seed the random number generator...
	glutInit(&argc, argv); // initialize the graphics library...
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA); // we will be using color display mode
	glutInitWindowPosition(50, 50); // set the initial position of our window
	glutInitWindowSize(width, height); // set the size of our window
	glutCreateWindow("OOP Project"); // set the title of our game window
	SetCanvasSize(width, height); // set the number of pixels...

	//Audio
	// Mix_OpenAudio (44100, MIX_DEFAULT_FORMAT, 2, 2048);
	// Mix_Music*  bgMusic = Mix_LoadMUS ("BATTLE UNDER A BROKEN SKY.mp3");
	// Mix_PlayMusic (bgMusic, -1);

	// Register your functions to the library,
	// you are telling the library names of function to call for different tasks.
	//glutDisplayFunc(display); // tell library which function to call for drawing Canvas.

	glutDisplayFunc(GameDisplay); // tell library which function to call for drawing Canvas.
	glutSpecialFunc(NonPrintableKeys); // tell library which function to call for non-printable ASCII characters
	glutKeyboardFunc(PrintableKeys); // tell library which function to call for printable ASCII characters
	// This function tells the library to call our Timer function after 1000.0/FPS milliseconds...
	glutTimerFunc(1000.0, Timer, 0);

	glutMouseFunc(MouseClicked);
	glutPassiveMotionFunc(MouseMoved); // Mouse
	glutMotionFunc(MousePressedAndMoved); // Mouse

	// now handle the control to library and it will call our registered functions when
	// it deems necessary...
	glutMainLoop();
	return 1;
}
#endif /* RushHour_CPP_ */
