/****************************************************************
*                          Практика                             *
*****************************************************************
* Project Type  : Win64 Console Application                     *
* Project Name  : practice                                      *
* File Name     : practice.cpp                                  *
* Language      : C/C++                                         *
* Programmer(s) : Мороз А.И.                                    *
* Modifyed By   : -                                             *
* Created       : 29/04/23                                      *
* Last Revision : 31/05/23                                      *
* Comments      : Вариант 6                                     *
****************************************************************/

#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
using namespace std;

/********************************************************************
*           Г Л О Б А Л Ь Н Ы Е   К О Н С Т А Н Т Ы                 *
********************************************************************/

// имя файла с исходными данными
//const string filename = "test0.txt"; //не существует 
//const string filename = "test1.txt"; // пустой файл
//const string filename = "test2.txt"; 
//const string filename = "test3.txt"; //ошибки в записи бортового номера и высоты ЛА
//const string filename = "test4.txt";
const string filename = "test5.txt";

struct Info { string Model; // модель ЛА
    char Number[10]; // бортовой номер
    double High; // высота ЛА
};//struct Info

struct IndexSort { int ind; //индекс
    double Parametr; // параметр сортировки - высота ЛА
};


/*********************************************************************
*              П Р О Т О Т И П Ы    Ф У Н К Ц И Й                   *
*********************************************************************/
int InputPlanes(string filename, int& N, Info* Planes);    //cчитывание структуры из файла и входной контроль

IndexSort* SortPlanes(int N, Info* Planes); // сортировка по эшелонам

void PrintPlanes(int N, Info* Planes);     // печать массива структур 

int Proverka(int N, Info* Planes);         // проверка на ошибки - бортовой номер и высота

/******************************************************************
*               О С Н О В Н А Я     П Р О Г Р А М М А             *
******************************************************************/
int main()
{
    Info Planes[100]; // массив структур

    setlocale(LC_ALL, "RUSSIAN"); // подключение русского языка
    //system("color F0"); // белый экран, черные буквы

    int N; // количество элементов в списке

    if (InputPlanes(filename, N, Planes) == 0 and Proverka(N, Planes) == 0)
    {
        PrintPlanes(N, Planes);
    }//if
}//main

/***********************************************************************
 *                Р Е А Л И З А Ц И Я    Ф У Н К Ц И Й                 *
 **********************************************************************/

// считывание структуры из файла и входной контроль
int InputPlanes(string filename, int& N, Info* Planes) {
    int i = 0; //переменная циклa

    ifstream file(filename); //объявление файловой переменной и открытие файла для чтения

    // проверка файла
    if (!file) // файл не найден
    {
        cout << "Файл " << filename << " не найден\n";
        return 1;
    } //if

    while (!file.eof()) 
    {
        file >> Planes[i].Model >> Planes[i].Number >> Planes[i].High;
        //cout << Planes[i].Model << Planes[i].Number << Planes[i].High << endl;
        i++;

        if ((file.eof()) && (file.fail())) 	// файл пуст
        {
            cout << "Файл " << filename << " пустой\n";
            file.close();
            return 2;
        } //if

        // ошибка при считывании
        if (!(file.eof()) && ((file.fail())))
        {
            cout << "Ошибка при считывании структуры из файла " << filename << ". Проверьте правильность данных в строке " << i << endl;
            file.close();
            return 3;
        }//if
    }//while

    N = i; // количество элементов в списке
    return 0;
}//InputPlanes

// сортировка по эшелонам
IndexSort* SortPlanes(int N, Info* Planes) 
{
    IndexSort* pInd = new IndexSort[N]; // создание массива структур сортировки
    IndexSort Swap; // переменная для перестановки

    int i, j; // переменные цикла
    for (i = 0; i < N; i++) {
        pInd[i].ind = i;
        pInd[i].Parametr = Planes[i].High;
    }//for

    // линейная сортировка
    for (i = 0; i < N - 1; i++)
        for (j = i + 1; j < N; j++) 
        {
            if (pInd[i].Parametr > pInd[j].Parametr) 
            {
                Swap = pInd[j];
                pInd[j] = pInd[i];
                pInd[i] = Swap;
            }//if
        }//for
    return pInd;
}//SortPlanes

// печать массива структур 
void PrintPlanes(int N, Info* Planes) {
    int i = 0;// переменная цикла
    IndexSort* Vec = SortPlanes(N, Planes); // указатель на массив структур сортировки

    
    cout << setw(5) << "\tМодель ЛА\t" << setw(5) << "Бортовой номер\t" << setw(5) << "\tВысота ЛА\t" << endl;
 
    for (i = 0; i < N; i++) 
    {
        cout << setw(5) << "\t" << Planes[Vec[i].ind].Model << setw(5) << "\t" << Planes[Vec[i].ind].Number
            << setw(5) << "\t" << "\t" << Planes[Vec[i].ind].High << endl;
    }//for

    delete[] Vec; //удаление массива структур сортировки
}//PrintPlanes

// проверка на ошибки - бортовой номер и высота
int Proverka(int N, Info* Planes) {
    int i, j; //переменные цикла
    int f; //флаг ошибки бортового номера
    int flag = 0; // флаг если найдена ошибка

    for (i = 0; i < N; i++) 
    {
        f = 0; // обнуление флага для каждой строчки
        if (strlen(Planes[i].Number) != 7)
            f = 1;

        if (!(Planes[i].Number[0] == 'Б' and Planes[i].Number[1] == '-'))
            f = 1;
        else {
            for (j = 2; j < 6; j++) 
            {
                if (!('0' <= Planes[i].Number[j])) 
                {
                    f = 1;
                    break;
                }//if
            }//for
        }//else

        if (f == 1)
        {
            cout << "Ошибка бортового номера в строке " << i + 1 << endl;
            flag = 1;
        }//if

        if (!(0.0 <= Planes[i].High and Planes[i].High <= 15.0))
        {
            cout << "Неверно указана высота ЛА в строке " << i + 1 << endl;
            flag = 1;
        }//if
    }//for
    return flag;
}//Proverka



