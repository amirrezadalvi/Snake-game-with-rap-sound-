#include<iostream>

int dificulty (int level)
{
	switch (level)
	{
		case 1 :return 200 ;
		case 2 :return 150 ;
		case 3 :return 100 ;
		case 4 :return 70 ; 
		case 5 :return 30 ;
		case 6 :return 10 ;
		case 7 :return 5 ;
	}
	return 1000 ;
}