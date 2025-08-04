#include <iostream>
#include <conio.h>
#include <Windows.h>
#include <MMsystem.h>

using namespace std;
bool gameOver;
int width = 20;
int height = 20;
int x, y, fruitX, fruitY, score;
int tailX[100], tailY[100]; //cordinates of the tail
int nTail; //count of the tail
int level ; //dificulty level

enum eDirecton { STOP = 0, LEFT, RIGHT, UP, DOWN, PAUSE};
eDirecton dir;

void sound (int) ;
int dificulty(int) ;
void Setup()
{
	
	cout << "Enter the width and height to start: \nwidth: " ;
	cin >> 	width ;
	cout << "\nheight:" ;
	cin >> 	height ;
	
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
}
void Draw()
{
    system("cls"); //system("clear");
    for (int i = 0; i < width+2; i++) //printing the top wall
        cout << "+";

    cout << endl;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if (j == 0) //walls
                cout << "+";

            if (i == y && j == x) //printing head
                cout << "O";

            else if (i == fruitY && j == fruitX) //printing fruit
                cout << "$";
            else
            {
               /* bool print = false;
                for (int k = 0; k < nTail; k++)
                {
                    if (tailX[k] == j && tailY[k] == i)
                    {
                        cout << "o";
                        print = true;
                    }
                }*/
                bool print = false;
                for (int k = 0; k < nTail; k++)
                {
                    if (tailX[k] == j && tailY[k] == i)
                    {
                        cout << "o";
                        print = true;
                    }
                }
                if (!print)
                    cout << " ";
            }


            if (j == width - 1)
                cout << "+";
        }
        cout << endl;
    }

    for (int i = 0; i < width+2; i++) //printing the bottom wall
        cout << "+";

    cout << endl;
    cout << "Score:" << score << endl;
}
void Input()
{
    if (_kbhit()) //kbhit returns boolean value
    {
        switch (_getch()) //getch returns the ascii value of the pressed button
        {
            case 'a':
                if (dir != RIGHT)
                    dir = LEFT;
                break;
            case 'd':
                if (dir != LEFT)
                    dir = RIGHT;
                break;
            case 'w':
                if (dir != DOWN)
                    dir = UP;
                break;
            case 's':
                if (dir != UP)
                    dir = DOWN;
                break;
          	case 'p' :
			  	dir = PAUSE ;
				  break ;     
            case 'q':
                gameOver = true;
                break;
        }
    }
}
void Logic()
{
	bool point = true ;
	if (score % 60 == 0)
		point = false ;
		
	if (x == fruitX && y == fruitY && point == false)
	{
		
		Beep (4000 , 25) ;
    	Beep (200 , 25) ;
    	Beep (300 , 25) ;
    	Beep (400 , 25) ;
    	Beep (600 , 25) ;
    	Beep (700 , 25) ;
    	
        score = score + (10*level);
        fruitX = rand() % width;
        fruitY = rand() % height;
	    point == true ;	
		
	}
    else if (x == fruitX && y == fruitY) //if fruit is eaten
    {
    	Beep (5000 , 25) ;
    	Beep (200 , 25) ;
    	Beep (300 , 25) ;
    	Beep (400 , 25) ;
    	
        score = score + (5*level);
        fruitX = rand() % width;
        fruitY = rand() % height;
        nTail++;
    }

    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x;
    tailY[0] = y;
    for (int i = 1; i < nTail; i++) //folowing tail
    {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    switch (dir) //changing direction
    {
        case LEFT:
            x--;
            break;
        case RIGHT:
            x++;
            break;
        case UP:
            y--;
            break;
        case DOWN:
            y++;
            break;
        case PAUSE :
           	cout << "\tGame is paused !! \n\tPress any key to continue\n";
		   	break ; 
        default:
            break;
    }
    if (x > width || x < 0 || y > height || y < 0) //if we hit the walls its gameover
        gameOver = true;
//    if (x >= width) x = 0; //mode 2 we can pass the walls
//    else if (x < 0) x = width - 1;
//    if (y >= height) y = 0;
//    else if (y < 0) y = height - 1;
	
    for (int i = 0; i < nTail; i++) //if we hit the tail its gameover
        if (tailX[i] == x && tailY[i] == y && dir != PAUSE)
            gameOver = true;


}


int main()
{
	cout << "Welcome !\nChoose your music style: \n1-Rap \n2-Instrumental\n" ;
	int n ; 
	cin >> n ;
	sound(n);
	system("cls") ;
	cout << "Select your dificult level: 1-7 : " ;
	cin >> level ;
	int dif = dificulty(level) ;
    Setup();
    while (!gameOver)
    {
        Draw();
        Input();
        Logic();
        Sleep(dif); //sleep(10);
    }
   PlaySound(TEXT("GameOver.wav"), NULL, SND_FILENAME | SND_ASYNC); //play gameover sfx
	system("pause") ;
    return 0;
}