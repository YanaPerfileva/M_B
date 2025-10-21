#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <Windows.h>
#include <iomanip>

#define SPACE ' '
#define size 10

const int Size = 10; // для передачи в функцию границ игрового поля
char got = 'X'; // Символ для попадания
char miss = '*'; // Символ для промаха
char deck_player = '0'; // символ расстановки корабля игрока
char deck_comp = '#';//символ расстановки корабля компьютера


const int MAX_SHIPS_comp = 10; // Максимальное количество кораблей
const int MAX_LENGTH_comp = 4; // Максимальная длина корабля

const int MAX_SHIPS_player = 10; // Максимальное количество кораблей
const int MAX_LENGTH_player = 4; // Максимальная длина корабля

//для компьютера
int shipLengths_comp[MAX_SHIPS_comp] = {4,3,3,2,2,2,1,1,1,1}; // Массив, коротый хранит длину каждого корабля.
// Индекс соответствует номеру корабля, а значение - длине этого корабля.

int shipHits_comp[MAX_SHIPS_comp];     // Массив, который хранит количество попаданий по каждому кораблю.
// Индекс соответствует номеру корабля, а значение - количество попаданий, полученных этим кораблем, изначально при расстановке они
//заполнены нулями

bool shipSunk_comp[MAX_SHIPS_comp];    // Массив, указывающий, потоплен ли каждый корабль.
// Индекс соответствует номеру корабля, а значение true обозначает, что корабль потоплен, 
//  false означает, что корабль все еще на плаву. При расстановке весь массив заполнен false

int shipCoordinates_comp[MAX_SHIPS_comp][MAX_LENGTH_comp][2]; // Массив, хранящий координаты частей каждого корабля.
// Первый индекс соответствует номеру корабля от 0 до 9,
// второй индекс соответствует части корабля (от 0 до 3),
// а третий индекс указывает на координату (0 - строка, 1 - столбец).

int shipCount_comp = 0; // Счетчик кораблей


int shipLengths_player[MAX_SHIPS_player] = { 4,3,3,2,2,2,1,1,1,1 }; // Массив, коротый хранит длину каждого корабля.
// Индекс соответствует номеру корабля, а значение - длине этого корабля.

int shipHits_player[MAX_SHIPS_player];  // Массив, который хранит количество попаданий по каждому кораблю.
// Индекс соответствует номеру корабля, а значение - количество попаданий, полученных этим кораблем.

bool shipSunk_player[MAX_SHIPS_player ];    // Массив, указывающий, потоплен ли каждый корабль.
// Индекс соответствует номеру корабля, а значение true обозначает, что корабль потоплен, 
//  false означает, что корабль все еще на плаву.

int shipCoordinates_player[MAX_SHIPS_player][MAX_LENGTH_player][2]; // Массив, хранящий координаты частей каждого корабля.
// Первый индекс соответствует номеру корабля от 0 до 9,
// второй индекс соответствует части корабля (от 0 до 3),
// а третий индекс указывает на координату (0 - строка, 1 - столбец).

int shipCount_player = 0; // Счетчик кораблей



// флот игрока
char fleet_player[size][size]
{
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
};
// флот компьютера
char fleet_computer[size][size]
{
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,SPACE,
};

//прототип функции проверки выхода за границы массива
bool isValid(int rows, int columns, int Size);

//прототип функции определяющий возможность расстановки корабля на игровом поле игрока
bool canPlaceShip_player(int startRows, int startColumns, int length, int direction, int Size);

//прототип функции определяющий возможность расстановки корабля на игровом поле компьютера
bool canPlaceShip_comp(int startRows, int startColumns, int length, int direction, int Size);

//прототип функции, который переводит букву в игровом поле, введенную пользователем в цифру строки
int Letter(char letter);

// функция вывода флота игрока и флота компьютера
void ShowFleet();

//прототип функции размещения кораблей игрока
void deck_ship_player(int lenht, char deck);

//прототип функции размещения краблей компьютера
void deck_ship_comp(int lenght, char deck);

// прототип функции выполнения хода игрока и проверки ранил или промахнулся 
bool makeMove_player(int row, int col);

//прототип функции для того что бы узнать потоплен ли корабль игрока
bool isShipSunk_comp(int shipIndex);

// прототип функции выполнения хода компьютера и проверки ранил или промахнулся
bool makeMove_comp(int row, int col);

//прототип функции для того что бы узнать потоплен ли корабль компьютера
bool isShipSunk_player(int shipIndex);

//прототип проверки все ли корабли потоплены у компьютера игроком
bool areAllShipsSunk_player();

//прототип проверки все ли корабли потоплены у игрока компьютером
bool areAllShipsSunk_сomp();

int main()
{
    system("chcp 1251 > NUL");
    srand(time(NULL));
    int columns_comp = 0; int rows_comp = 0;
    int answer = -1;
    std::cout << R"(                                             Добро пожаловать в игру "Морской бой"!

                                                                    х
                                                                    хх
                                                                    ххх
                                                                    хххх    
                                                                    ххххх   
                                                                    х
                                                                    х
                                                                    х
                                                           ххххххххххххххххххх
                                                            ххххххххххххххххх
                                                             ххххххххххххххх
                                                              ххххххххххххх

                                        Ваш противник уже готов к бою, теперь настало Ваше время. 
                                        1.) Расставьте свой флот стратегически, но будьте осторожны: 
                                не размещайте корабли слишком близко друг к другу, чтобы избежать перекидывания 
                                                       огня в случае попадания.
                                       2.) Будьте внимательны! Игровое поле состоит из цифр от 1 до 10 и букв 
                                  от А до К. Ввод букв осуществляется согласно русской раскладке клавиатуры.
                                           В вашем распоряжении — целых 10 кораблей. Удачи в сражении!
                                                            Начать сражение? 
                                                       Чтобы начать игру, нажмите 1.
                                                       Для выхода из игры нажмите 0.
                                                                   )";
    std::cout << std::endl;
    std::cin >> answer;
    if (answer != 1)
    {
        std::cout << "Игра закончилась, не успев начаться :(\n";
    }
    else
    {
        system("cls");
        deck_ship_comp(4, deck_comp);
        deck_ship_comp(3, deck_comp);
        deck_ship_comp(3, deck_comp);
        deck_ship_comp(2, deck_comp);
        deck_ship_comp(2, deck_comp);
        deck_ship_comp(2, deck_comp);
        deck_ship_comp(1, deck_comp);
        deck_ship_comp(1, deck_comp);
        deck_ship_comp(1, deck_comp);
        deck_ship_comp(1, deck_comp);
        ShowFleet();

        std::cout << "Установите четырёхпалубный корабль.\n";
        deck_ship_player(4, deck_player);
        system("cls");
        ShowFleet();
        std::cout << "Установите трёхпалубные корабли.\n";
        std::cout << "Первый трёхпалубный корабль:\n";
        deck_ship_player(3, deck_player);
        system("cls");
        ShowFleet();
        std::cout << "Второй трёхпалубный корабль:\n";
        deck_ship_player(3, deck_player);
        system("cls");
        ShowFleet();
        std::cout << "Установите двухпалубные корабли.\n";
        std::cout << "Первый двухпалубный корабль:\n";
        deck_ship_player(2, deck_player);
        system("cls");
        ShowFleet();
        std::cout << "Второй двухпалубный корабль:\n";
        deck_ship_player(2, deck_player);
        system("cls");
        ShowFleet();
        std::cout << "Третий двухпалубный корабль:\n";
        deck_ship_player(2, deck_player);
        system("cls");
        ShowFleet();
        std::cout << "Установите однопалубные корабли.\n";
        std::cout << "Первый однопалубный корабль:\n";
        deck_ship_player(1, deck_player);
        system("cls");
        ShowFleet();
        std::cout << "Второй однопалубный корабль:\n";
        deck_ship_player(1, deck_player);
        system("cls");
        ShowFleet();
        std::cout << "Третий однопалубный корабль:\n";
        deck_ship_player(1, deck_player);
        system("cls");
        ShowFleet();
        std::cout << "Четвертый однопалубный корабль:\n";
        deck_ship_player(1, deck_player);
        system("cls");
        ShowFleet();

        int rows = 0, columns = 0; char letter;
        bool hit = true; // Флаг для отслеживания попаданий

        while (hit)
        {
            while (hit) {
                std::cout << "Куда выстрелите?\n Цифра: ";
                std::cin >> rows;
                do {
                    if (rows < 1 || rows > 10)
                    {
                        std::cout << "Такой цифры нет в морском флоте. Введите другую цифру.\n";
                        std::cin >> rows;
                    }
                } while (rows < 1 || rows > 10);
                std::cout << "Буква: ";
                std::cin >> letter;
                do
                {
                    if (letter != char(192) && letter != char(193) && letter != char(194) &&
                        letter != char(195) && letter != char(196) && letter != char(197) &&
                        letter != char(198) && letter != char(199) && letter != char(200) &&
                        letter != char(202) && letter != char(224) && letter != char(225) &&
                        letter != char(226) && letter != char(227) && letter != char(228) &&
                        letter != char(229) && letter != char(230) && letter != char(231) &&
                        letter != char(232) && letter != char(234))//пользователь может вводить 
                        //заглавные или строчные буквы, от А до К.
                    {
                        std::cout << "Такой буквы нет в морском флоте. Введите другую букву\n";
                        std::cin >> letter;
                    }

                } while (letter != char(192) && letter != char(193) && letter != char(194) &&
                    letter != char(195) && letter != char(196) && letter != char(197) &&
                    letter != char(198) && letter != char(199) && letter != char(200) &&
                    letter != char(202) && letter != char(224) && letter != char(225) &&
                    letter != char(226) && letter != char(227) && letter != char(228) &&
                    letter != char(229) && letter != char(230) && letter != char(231) &&
                    letter != char(232) && letter != char(234));
                // цикл выполняется до тех пор, пока пользователь не введет
                // заглавную или маленькую русскую букву
                rows--;
                columns = Letter(letter); //функция которая переводит букву в цифру для игрового поля который на экране
                hit = makeMove_player(rows, columns); // Выполняем ход
                ShowFleet();

            }

            if (!hit)
            {
                std::cout << "Теперь ход компьютера.\n";

            }
            hit = true;
            while (hit)
            {

                std::cout << "Стреляет компьютер:\n";
                rows_comp = rand() % size;
                columns_comp = rand() % size;
                hit = makeMove_comp(rows_comp, columns_comp); // Выполняем ход
                ShowFleet();


            }
            if (!hit)
            {
                std::cout << "Теперь ходите Вы.\n";

            }
            hit = true;
        }
    }
}
    


bool isValid(int rows, int columns, int Size)
{
    if
        (rows >= 0 && rows < Size && columns >= 0 && columns < Size)
    {
        return true;
    }
    else
    {
        return false;
    }
} //данная функция проверяет находится ли клетка с координатами rows и columns в пределах игрового поля
//bool подразумевает что если клетка находится в пределах игрового поля то возвращается true. True возвращается в случае
//если все условия верны, то есть индекс строки и столбца не должен быть отрицательным и выходить за границы массива.


bool canPlaceShip_player(int startRows, int startColumns, int length, int direction, int Size)
//Эта функция определяет, можно ли разместить корабль заданной длины (length)
// начиная с координат (startRow, startCol) в определённом направлении (direction) 
// на игровом поле fleet_player. Она учитывает как границы поля, так и наличие других 
// кораблей в соседних клетках (включая диагональные).
{
    //fleet_player[][size] - игровое поле на котором располагаются корабли
    // startRows - начальная координата первой клетки (строка)
    // startColumns - начальная координата первой клетки (столбец)
    // length - длина корабля
    // direction - направление (в моей игре 4 направления: вверх, вниз, вправо, влево)
    // SIZE - размер игрового поля,для встроенной в эту функцию - функции isValid.
    // Проходим по всем клеткам, которые займет корабль
    for (int i = 0; i < length; ++i) //Этот цикл перебирает все палубы корабля
    {
        int rows = startRows; // координата передается в переменную
        int columns = startColumns; // координата передается в переменную

        // Определяем координаты текущей клетки в зависимости от направления
        if (direction == 1) { // Вниз. Если пользователь захочет расположить корабль относительно первой 
            //координаты, то будут меняться строки, прибавляя + 1 с каждой палубой
            rows += i;
        }
        else if (direction == 2) { // Вверх. Если пользователь захочет расположить корабль относительно первой 
            //координаты, то будут меняться строки, убавляя - 1 с каждой палубой
            rows -= i;
        }
        else if (direction == 3) { // Вправо.Если пользователь захочет расположить корабль относительно первой 
            //координаты, то будут меняться столбцы, прибавляя + 1 с каждой палубой
            columns += i;
        }
        else if (direction == 4) { // Влево. Если пользователь захочет расположить корабль относительно первой 
            //координаты, то будут меняться столбцы, убавляя - 1 с каждой палубой
            columns -= i;
        }

        // Проверяем, что клетка находится в пределах поля
        if (!isValid(rows, columns, Size)) {
            return false; // Выход за границы 
        }

        // Проверяем все соседние клетки (включая диагональные). 
        // Данный вложенный цикл проверяет все 8 клеток вокруг одной, 
        for (int k = -1; k <= 1; ++k) //этот цикл преебирает строки. i = - 1 - строка выше переданной координаты,
            // i = 0 - строка текущей координаты. i = 1 - строка ниже переданной координаты 
        {
            for (int l = -1; l <= 1; ++l)//этот цикл преебирает столбццы. j = - 1 - столбец левее переданной координаты,
                //  j = 0 - столбец текущей координаты. j = 1 - столбец правее переданной координаты 
            {
                int newRow = rows + k; // вычисляет индекс соседней клетки
                int newCol = columns + l; // вычисляет индекс соседнего столбца


                if (l == 0 && k == 0) continue; //Если x = 0 и y = 0, это означает, 
                //что мы проверяем саму клетку, в которой находится текущая палуба. 
                // Нет смысла проверять саму себя, поэтому используется continue, 
                // чтобы перейти к следующей итерации цикла.

                // Проверяем, что соседняя клетка находится в пределах поля
                if (isValid(newRow, newCol, Size))
                {
                    // Если в соседней клетке есть корабль, размещение невозможно
                    if (fleet_player[newRow][newCol] != SPACE)
                    {
                        return false; // Рядом есть корабль
                    }
                }
            }
        }
    }
    // Если все проверки пройдены, размещение возможно
    return true;
}

bool canPlaceShip_comp(int startRows, int startColumns, int length, int direction, int Size)
// таже функуция, только проверяет расстановку кораблей компьютера
{
    //fleet_player[][size] - игровое поле на котором располагаются корабли
    // startRows - начальная координата первой клетки (строка)
    // startColumns - начальная координата первой клетки (столбец)
    // length - длина корабля
    // direction - направление (в моей игре 4 направления: вверх, вниз, вправо, влево)
    // SIZE - размер игрового поля,для встроенной в эту функцию - функции isValid.
    // Проходим по всем клеткам, которые займет корабль
    for (int i = 0; i < length; ++i) //Этот цикл перебирает все палубы корабля
    {
        int rows = startRows; // координата передается в переменную
        int columns = startColumns; // координата передается в переменную

        // Определяем координаты текущей клетки в зависимости от направления
        if (direction == 1) { // Вниз. Если пользователь захочет расположить корабль относительно первой 
            //координаты, то будут меняться строки, прибавляя + 1 с каждой палубой
            rows += i;
        }
        else if (direction == 2) { // Вверх. Если пользователь захочет расположить корабль относительно первой 
            //координаты, то будут меняться строки, убавляя - 1 с каждой палубой
            rows -= i;
        }
        else if (direction == 3) { // Вправо.Если пользователь захочет расположить корабль относительно первой 
            //координаты, то будут меняться столбцы, прибавляя + 1 с каждой палубой
            columns += i;
        }
        else if (direction == 4) { // Влево. Если пользователь захочет расположить корабль относительно первой 
            //координаты, то будут меняться столбцы, убавляя - 1 с каждой палубой
            columns -= i;
        }

        // Проверяем, что клетка находится в пределах поля
        if (!isValid(rows, columns, Size)) {
            return false; // Выход за границы 
        }

        // Проверяем все соседние клетки (включая диагональные). 
        // Данный вложенный цикл проверяет все 8 клеток вокруг одной, 
        for (int k = -1; k <= 1; ++k) //этот цикл преебирает строки. i = - 1 - строка выше переданной координаты,
            // i = 0 - строка текущей координаты. i = 1 - строка ниже переданной координаты 
        {
            for (int l = -1; l <= 1; ++l)//этот цикл преебирает столбццы. j = - 1 - столбец левее переданной координаты,
                //  j = 0 - столбец текущей координаты. j = 1 - столбец правее переданной координаты 
            {
                int newRow = rows + k; // вычисляет индекс соседней клетки
                int newCol = columns + l; // вычисляет индекс соседнего столбца


                if (k == 0 && l == 0) continue; //Если x = 0 и y = 0, это означает, 
                //что мы проверяем саму клетку, в которой находится текущая палуба. 
                // Нет смысла проверять саму себя, поэтому используется continue, 
                // чтобы перейти к следующей итерации цикла.

                // Проверяем, что соседняя клетка находится в пределах поля
                if (isValid(newRow, newCol, Size))
                {
                    // Если в соседней клетке есть корабль, размещение невозможно
                    if (fleet_computer[newRow][newCol] != SPACE)
                    {
                        return false; // Рядом есть корабль
                    }
                }
            }
        }
    }
    // Если все проверки пройдены, размещение возможно
    return true;

}

int Letter(char letter)
{
    int columns = -1;

    switch (letter) // преобразование буквы в цифру
    {
    case (char(192)):
    case (char(224)):
    {
        columns = 0;
        break;
    }
    case (char(193)):
    case (char(225)):
    {
        columns = 1;
        break;
    }
    case (char(194)):
    case (char(226)):
    {
        columns = 2;
        break;
    }
    case (char(195)):
    case (char(227)):
    {
        columns = 3;
        break;
    }
    case (char(196)):
    case (char(228)):
    {
        columns = 4;
        break;
    }
    case (char(197)):
    case (char(229)):
    {
        columns = 5;
        break;
    }
    case (char(198)):
    case (char(230)):
    {
        columns = 6;
        break;
    }
    case (char(199)):
    case (char(231)):
    {
        columns = 7;
        break;
    }
    case (char(200)):
    case (char(232)):
    {
        columns = 8;
        break;
    }
    case (char(202)):
    case (char(234)):
    {
        columns = 9;
        break;
    }

    default:
    {
        std::cout << "Такой буквы нет в морском флоте.";
    }
    }
    return columns;
}

void ShowFleet()
{
std::cout << "\t\tФлот противника\t\t\t\t\t\t\t Ваш флот" << std::endl;
std::cout << "---------------------------------------------\t\t\t---------------------------------------------\n";
std::cout << "|:/ | а | б | в | г | д | е | ж | з | и | к |\t\t\t|:) | а | б | в | г | д | е | ж | з | и | к |\n";

for (int i = 0; i < size; ++i) {
    std::cout << "|---|---|---|---|---|---|---|---|---|---|---|\t\t\t|---|---|---|---|---|---|---|---|---|---|---|\n";

    // я использовала билиотеку иоманип, что бы выровнять с учетом нумерации состоящей из 1 и 2 символов
    std::cout << "| " << std::setw(2) << i + 1 << "|";

    
    for (int j = 0; j < size; ++j) {
        if (fleet_computer[i][j] == deck_comp) {
            std::cout << "   |"; // Заменяем корабль на три пробела и разделитель
        }
        else {
            std::cout << " " << fleet_computer[i][j] << " |"; 
        }
    }

    std::cout << "\t\t\t| " << std::setw(2) << i + 1 << "|";

    
    for (int j = 0; j < size; ++j) {
        std::cout << " " << fleet_player[i][j] << " |";
    }

    std::cout << std::endl;
}

std::cout << "---------------------------------------------\t\t\t---------------------------------------------\n";
}

void deck_ship_player(int lenght, char deck_player)
{
    int Var = 0; // переменная для варианта направления
    int rows = 0; //строка
    int columns = 0; //столбец
    char letter; // буква
    bool borders = false; // логическая переменная, для того что бы оставаться в цикле
    while (!borders)
    {
        std::cout << "Где расположим первую палубу из " << lenght;
        std::cout << "\nЦифра по вертикале:";
        std::cin >> rows;
        do {
            if (rows < 1 || rows > 10)
            {
                std::cout << "\nТакой цифры нет в морском флоте. Введите другую цифру.\n";
                std::cin >> rows;
            }
        } while (rows < 1 || rows > 10);
        std::cout << "Буква по горизонтале: ";
        std::cin >> letter;
        do
        {
            if (letter != char(192) && letter != char(193) && letter != char(194) &&
                letter != char(195) && letter != char(196) && letter != char(197) &&
                letter != char(198) && letter != char(199) && letter != char(200) &&
                letter != char(202) && letter != char(224) && letter != char(225) &&
                letter != char(226) && letter != char(227) && letter != char(228) &&
                letter != char(229) && letter != char(230) && letter != char(231) &&
                letter != char(232) && letter != char(234))//пользователь может вводить
                //заглавные или строчные буквы, от А до К.
            {
                std::cout << "\nТакой буквы нет в морском флоте. Введите другую букву\n";
                std::cin >> letter;
            }

        } while (letter != char(192) && letter != char(193) && letter != char(194) &&
            letter != char(195) && letter != char(196) && letter != char(197) &&
            letter != char(198) && letter != char(199) && letter != char(200) &&
            letter != char(202) && letter != char(224) && letter != char(225) &&
            letter != char(226) && letter != char(227) && letter != char(228) &&
            letter != char(229) && letter != char(230) && letter != char(231) &&
            letter != char(232) && letter != char(234));
        // цикл выполняется до тех пор, пока пользователь не введет
        // заглавную или маленькую русскую букву
        rows--;
        columns = Letter(letter); //функция которая переводит букву в цифру для игрового поля который на экране.

        std::cout << "Варианты расположения корабля относительно первой палубы?\n";
        std::cout << "1. Вниз\n2. Вверх\n3. Вправо\n4. Влево\n";
        std::cin >> Var;

        // Проверка корректности ввода
        while (Var < 1 || Var > 4) {
        std::cout << "Значение должно быть от 1 до 4\n";
        std::cin >> Var; // Повторный ввод, если некорректное значение
        }
        // Проверка возможности размещения с учетом выбранного направления
        if (!canPlaceShip_player(rows, columns, lenght, Var, size)) 
        {
            std::cout << "Вы пытаетесь поставить корабль слишком близко к другому кораблю или пытаетесь расположить часть корабля на суше. Выберите другую координату.\n";
            continue; // Если размещение невозможно, продолжаем цикл
        }
        // Запись информации о корабле
        shipHits_player[shipCount_player] = 0; // в массив передается информация о том, что попаданий нет
        shipSunk_player[shipCount_player] = false; // и то что корабль не потоплен
        // Размещение корабля
        for (int i = 0; i < lenght; i++) {
            int newRow = rows; //строка 
            int newCol = columns; //столбец

            switch (Var) {
            case 1: // Вниз
                newRow += i;
                break;
            case 2: // Вверх
                newRow -= i;
                break;
            case 3: // Вправо
                newCol += i;
                break;
            case 4: // Влево
                newCol -= i;
                break;
            default:
                std::cout << "Некорректный вариант!\n";
                return; // Выход из функции
            }

            // Проверка границ
            if (newRow < 0 || newRow >= size || newCol < 0 || newCol >= size) {
                std::cout << "Корабль выходит за границы поля! Попробуйте снова.\n";
                borders = false; // Не завершать цикл, если есть ошибка
                break;
            }

            // Сохранение координат и размещение палубы корабля
            shipCoordinates_player[shipCount_player][i][0] = newRow;
            shipCoordinates_player[shipCount_player][i][1] = newCol;
            fleet_player[newRow][newCol] = deck_player; // Размещаем палубу корабля


        }
        borders = true; // Завершаем цикл
        shipCount_player++; // Увеличиваем счетчик кораблей
    }
}
    
void deck_ship_comp(int length, char deck_comp) {
    bool borders = false;
    int rows = 0;
    int columns = 0;
    int Var = 0;

    while (!borders) {
        rows = rand() % size;
        columns = rand() % size;
        Var = rand() % 4 + 1; // Направление

        // Проверка размещения корабля
        if (!canPlaceShip_comp(rows, columns, length, Var, size)) {
            continue; // Если размещение невозможно, продолжаем цикл
        }
        // Запись информации о корабле
        shipHits_comp[shipCount_comp] = 0; // в массив передается информация о том, что попаданий нет
       shipSunk_comp[shipCount_comp] = false; // и то что корабль не потоплен
        // Размещение корабля
        for (int i = 0; i < length; i++) {
            int newRow = rows; //строка 
            int newCol = columns; //столбец

            switch (Var) {
            case 1: // Вниз
                newRow += i;
                break;
            case 2: // Вверх
                newRow -= i;
                break;
            case 3: // Вправо
                newCol += i;
                break;
            case 4: // Влево
                newCol -= i;
                break;
            default:
                return; // Выход из функции
            }

            // Проверка границ
            if (newRow < 0 || newRow >= size || newCol < 0 || newCol >= size) {
                borders = false; // Не завершать цикл, если есть ошибка
                break;
            }

            // Сохранение координат и размещение палубы корабля
            shipCoordinates_comp[shipCount_comp][i][0] = newRow;
            shipCoordinates_comp[shipCount_comp][i][1] = newCol;
            fleet_computer[newRow][newCol] = deck_comp; // Размещаем палубу корабля
           
           

        }
        borders = true; // Завершаем цикл
        shipCount_comp++; // Увеличиваем счетчик кораблей
    }
}
bool isShipSunk_comp(int shipIndex)
{
    //Если количество попаданий по кораблю shipHits_comp[shipIndex] 
    //равно его длине shipLengths_comp[shipIndex], значит, корабль потоплен.
    if (shipHits_player[shipIndex] == shipLengths_player[shipIndex]) {
        //shipSunk_player[shipIndex] = true; // Отмечаем корабль как потопленный
        return true; // Корабль потоплен
    }
    return false; // Корабль не потоплен
}

bool makeMove_comp(int row, int col)
{
    if (fleet_player[row][col] == deck_player) { // Если попал
        fleet_player[row][col] = got; // Отмечаем попадание
        std::cout << "Попадание!\n";
        // Увеличиваем количество попаданий для соответствующего корабля
        for (int i = 0; i < shipCount_player; ++i) {
            // цикл роходит по всем кораблям игрока и их частям, чтобы проверить, попал ли игрок в одну из них.
            for (int j = 0; j < shipLengths_player[i]; ++j) 
            {
                if (shipCoordinates_player[i][j][0] == row && shipCoordinates_player[i][j][1] == col)
                {//Если координаты выстрела совпадают с координатами части корабля, 
                    //увеличивается счетчик попаданий для соответствующего корабля.
                    shipHits_player[i]++; // Увеличиваем количество попаданий

                    // Проверяем, потоплен ли корабль
                    if (isShipSunk_comp(i) && !shipSunk_player[i]) {
                        std::cout << "Корабль потоплен!\n"; // Сообщаем о потоплении корабля
                        shipSunk_player[i] = true; // Устанавливаем статус потопления
                    }  
                    if (areAllShipsSunk_сomp())
                    {
                        std::cout << "Поздравляем! Вы выиграли!\n"; // Сообщаем о победе
                        return false;
                    }
                    return true; // Возвращаем true, если попали  
                }
            }
        }
    }
    else if (fleet_player[row][col] == SPACE) 
    {//если клетка выбранной координатой была пустой, то
        fleet_player[row][col] = miss; // Отмечаем промах
        std::cout << "Промах!\n";
        return false; // Возвращаем false, если промах
    }
    else 
    {
        std::cout << "Эта клетка уже была обстреляна!\n"; // иначк сообщаем о повторном обстреле
        return false; // Возвращаем false, если клетка уже обстреляна
    }
}

bool areAllShipsSunk_сomp()
{
    for (int i = 0; i < shipCount_player; ++i) 
    {  // цикл проходит по всем кораблям компьютера, в массиве который изначально был заполнен 
        //false и ессли хотя бы один корабль не потоплен
        if (!shipSunk_player[i]) {
            return false; // Если хотя бы один корабль не потоплен, возвращаем false
        }
    }
    return true; // Все корабли потоплены
}

bool isShipSunk_player(int shipIndex)
{
    // Проверяем, потоплен ли корабль, если количество попаданий равно длине корабля
    if (shipHits_comp[shipIndex] == shipLengths_comp[shipIndex]) {
        return true; // Корабль потоплен
    }
    return false; // Корабль не потоплен
}

bool makeMove_player(int row, int col)
{
    if (fleet_computer[row][col] == deck_comp) { // Если попал
        fleet_computer[row][col] = got; // Отмечаем попадание
        std::cout << "Попадание!\n";

        // Увеличиваем количество попаданий для соответствующего корабля
        for (int i = 0; i < shipCount_comp; ++i) {
            // Проверяем, попали ли в какую-либо часть корабля
            for (int j = 0; j < shipLengths_comp[i]; ++j) {
                if (shipCoordinates_comp[i][j][0] == row && shipCoordinates_comp[i][j][1] == col) {
                    shipHits_comp[i]++; // Увеличиваем количество попаданий

                    // Проверяем, потоплен ли корабль
                    if (isShipSunk_player(i) && !shipSunk_comp[i]) {
                        std::cout << "Корабль потоплен!\n"; // Сообщаем о потоплении корабля
                        shipSunk_comp[i] = true; // Устанавливаем статус потопления в массиве
                    } 
                    if (areAllShipsSunk_player())
                    {
                        std::cout << "Поздравляем! Вы выиграли!\n"; // Сообщаем о победе
                        
                    }
                    return true; // Возвращаем true, если попали  
                    
                }
            }
        }
    }
    else if (fleet_computer[row][col] == SPACE) {
        fleet_computer[row][col] = miss; // Отмечаем промах
        std::cout << "Промах!\n";
        return false; // Возвращаем false, если промах
    }
    else {
        std::cout << "Эта клетка уже была обстреляна!\n"; // Сообщаем о повторном обстреле
        return false; // Возвращаем false, если клетка уже обстреляна
    }
}

bool areAllShipsSunk_player()
{
    for (int i = 0; i < shipCount_comp; ++i) 
    {
       // цикл проходит по всем кораблям компьютера, в массиве который изначально был заполнен 
        //false и ессли хотя бы один корабль не потоплен
        if (!shipSunk_comp[i]) {
            return false; //возвращаем false
        }
    }
    return true; // Все корабли потоплены
}


