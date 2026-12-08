# Virst Project. Cramer's rule application.

> Мой первый проект я собираюсь написать на С++. Основная задумка, чтобы пользователь вводил систему линейных алгебраических уравнений, а программа определяла, сколько в ней неизвестных переменных, вычисляла их и выводила на экран. Использовать программа будет метод Крамера (возможно метод поменяется в процессе углубления в материал). Если главный определитель detA будет равен нулю, то программа должна будет вычислить, имеет система бесконечное количество решений или не имеет решений вовсе и выводит сообщение в консоль.

> Для начала я написал программу, которая запрашивает у пользователя в консоли систему линейных алгебраических уравнений с двумя неизвестными, находит их с помощью метода Крамера и выводит в консоль. В случаи, если главный определитель detA будет равен нулю, программа выводит сообщение. Весь код представлен ниже:

## Исходный код программы 
```cpp
#include <iostream>
#include <string>

int main()
{
	setlocale(LC_ALL, "Rus");

	int const ROWS = 2;
	int const COLS = 3;
	double x1, x2;

	int sustem2X2[ROWS][COLS];
	std::string ans[COLS]{ "коэффициент x1 ", "коэффициент x2 ", "свободный член " };

	for (int i{ 0 }; i < ROWS; i++)
	{
		for (int j{}; j < COLS; j++)
		{
		    std::cout << "Введите " << ans[j] << i + 1 << "-го уравнения: ";
			std::cin >> sustem2X2[i][j];
		}
	}

	int detA = sustem2X2[0][0] * sustem2X2[1][1] - sustem2X2[0][1] * sustem2X2[1][0];

	if (detA == 0)
	{
		std::cout << "Система имеет бесконечное количество решений или не имеет решений вовсе! ";
	}
	else
	{
		x1 = (sustem2X2[0][2] * sustem2X2[1][1] - sustem2X2[0][1] * sustem2X2[1][2]) / detA;
		x2 = (sustem2X2[0][0] * sustem2X2[1][2] - sustem2X2[0][2] * sustem2X2[1][0]) / detA;

		std::cout << "Корни системы равны: " << std::endl << "x1 = " << x1 << std::endl << "x2 = " << x2;
	}

	return 0;

}
```

> Далее я решил расширить свою программу, добавив выбор пользователю сколько будет неизвестных. Для этого выводиться строчка в консоль. Если было выбрано 2 или 3 переменных, то программа решала систему линейных алгебраических уравнений методом Крамера. Но если пользователь выберет 4 (пока что это мое максимальное количество неизвестных, которое я могу найти), то программа переходит к методу Гаусса. Сделана это потому что метод Крамера рассчитан для маленьких систем, если определитель матрицы будет 4 порядка, то метод Крамера становиться либо невозможным, либо очень сложным.

> Я разбил метод Крамера на две функции типа void. Sustem2X2 при вызове решает систему уравнений с двумя неизвестными, а sustem3X3 с тремя. Вот как обе функции выглядят в редакторе:

## Исходный код функций метода Крамера
```cpp
#include <iostream>
#include <string>

void sustem2X2()
{
	int const ROWS = 2;
	int const COLS = 3;
	double x1, x2;

	int sustem2X2[ROWS][COLS];
	std::string ans[COLS]{ "коэффициент x1 ", "коэффициент x2 ", "свободный член " };

	for (int i{ 0 }; i < ROWS; i++)
	{
		for (int j{}; j < COLS; j++)
		{
			std::cout << "Введите " << ans[j] << i + 1 << "-го уравнения: ";
			std::cin >> sustem2X2[i][j];
		}
	}

	int detA = sustem2X2[0][0] * sustem2X2[1][1] - sustem2X2[0][1] * sustem2X2[1][0];

	if (detA == 0)
	{
		std::cout << "Система имеет бесконечное количество решений или не имеет решений вовсе! ";
	}
	else
	{
		x1 = (sustem2X2[0][2] * sustem2X2[1][1] - sustem2X2[0][1] * sustem2X2[1][2]) / detA;
		x2 = (sustem2X2[0][0] * sustem2X2[1][2] - sustem2X2[0][2] * sustem2X2[1][0]) / detA;

		std::cout << "Корни системы равны: " << std::endl << "x1 = " << x1 << std::endl << "x2 = " << x2;
	}
}

void sustem3X3()
{
	int const ROWS = 3;
	int const COLS = 4;
	double x1, x2, x3;

	int sustem3x3[ROWS][COLS];
	std::string ans[COLS]{ "коэффициент x1 ", "коэффициент x2 ", "коэффициент x3 ", "свободный член " };

	for (int i{ 0 }; i < ROWS; i++)
	{
		for (int j{}; j < COLS; j++)
		{
			std::cout << "Введите " << ans[j] << i + 1 << "-го уравнения: ";
			std::cin >> sustem3x3[i][j];
		}
	}

	int detA = (sustem3x3[0][0] * sustem3x3[1][1] * sustem3x3[2][2] + sustem3x3[0][1] * sustem3x3[1][2] * sustem3x3[2][0] + sustem3x3[0][2] * sustem3x3[1][0] * sustem3x3[2][1]) -
		(sustem3x3[0][2] * sustem3x3[1][1] * sustem3x3[2][0] + sustem3x3[0][0] * sustem3x3[1][2] * sustem3x3[2][1] + sustem3x3[0][1] * sustem3x3[1][0] * sustem3x3[2][2]);

	if (detA == 0)
	{
		std::cout << "Система имеет бесконечное количество решений или не имеет решений вовсе! ";
	}
	else
	{
		x1 = ((sustem3x3[0][3] * sustem3x3[1][1] * sustem3x3[2][2] + sustem3x3[0][1] * sustem3x3[1][2] * sustem3x3[2][3] + sustem3x3[0][2] * sustem3x3[1][3] * sustem3x3[2][1]) -
			(sustem3x3[0][2] * sustem3x3[1][1] * sustem3x3[2][3] + sustem3x3[0][3] * sustem3x3[1][2] * sustem3x3[2][1] + sustem3x3[0][1] * sustem3x3[1][3] * sustem3x3[2][2])) / (double)detA;

		x2 = ((sustem3x3[0][0] * sustem3x3[1][3] * sustem3x3[2][2] + sustem3x3[0][3] * sustem3x3[1][2] * sustem3x3[2][0] + sustem3x3[0][2] * sustem3x3[1][0] * sustem3x3[2][3]) -
			(sustem3x3[0][2] * sustem3x3[1][3] * sustem3x3[2][0] + sustem3x3[0][0] * sustem3x3[1][2] * sustem3x3[2][3] + sustem3x3[0][3] * sustem3x3[1][0] * sustem3x3[2][2])) / (double)detA;

		x3 = ((sustem3x3[0][0] * sustem3x3[1][1] * sustem3x3[2][3] + sustem3x3[0][1] * sustem3x3[1][3] * sustem3x3[2][0] + sustem3x3[0][3] * sustem3x3[1][0] * sustem3x3[2][1]) -
			(sustem3x3[0][3] * sustem3x3[1][1] * sustem3x3[2][0] + sustem3x3[0][0] * sustem3x3[1][3] * sustem3x3[2][1] + sustem3x3[0][1] * sustem3x3[1][0] * sustem3x3[2][3])) / (double)detA;

		std::cout << "Корни системы равны: " << std::endl << "x1 = " << x1 << std::endl << "x2 = " << x2 << std::endl << "x3 = " << x3;
	}
}
```

> Для того, чтобы моя программа работала, не хватает только функции main, в которой я реализую выбор количества неизвестных и с помощью цикла switch выбор функции метода Крамера. Вот так вот выглядит функция main:

## Исходный код функции main
```cpp
#include <iostream>
#include <string>

int main()
{
	setlocale(LC_ALL, "Rus");

	int n;
	std::cout << "Введите количество переменных в системе уравнений: ";
	std::cin >> n;

	switch (n)
	{
	case 2:
		sustem2X2();
		break;
	case 3:
		sustem3X3();
		break;
	default:
		std::cout << "Методом крамера не решить данную систему: ";
		break;
	}
	return 0;
}
```

> В дальнейших планах о проекте. Я хочу добавить метод Гаусса в свою программу, чтобы находить 4 неизвестных переменных. После я хотел бы сделать что то с интерфейсом, чтобы в конечном итоге у меня получилось не консольное приложение, а полноценные приложение со своим маленьким и удобным интерфейсом введение системы, выбором количества неизвестных и красивым выводом ответа. Так же в планах углубиться в системы алгебраических линейных уравнений и узнать, как можно искать еще больше переменных для дальнейшего расширения своего приложения. На этом у меня все

> Продолжаю создания своего первого проекта. Все обдумав я принял решения ограничится 4-мя неизвестными переменными. Сподвигло меня сделать это сложность реализации, так как дальше идет сложный код, который я вряд ли смогу написать. Поэтому я хочу доделать свой код в Visual Studeo для полноценного, провести тесты правильности работы кода и приступить к интерфейсу, что станет заключительным элементом проекта.

> Для начала я создал функцию void, которая принимает целочисленное значение (это значение пользователь будет указывать в функции main). Далее я создал vector, который имитирует расширенную матрицу размером n на n + 1

```cpp
void GaussMethod(int n) 
{
    vector<vector<double>> a(n, vector<double>(n + 1));
}
```

> Далее я прошу у пользователя ввести саму систему, используя вложенный цикл for. Выглядит это вот так вот:

```cpp
void GaussMethod(int n) 

    vector<vector<double>> a(n, vector<double>(n + 1));

    cout << "\nВведите коэффициенты матрицы и свободные члены построчно:\n";
    
    for (int i = 0; i < n; i++) {
        cout << "Уравнение " << i + 1 << ": ";
        for (int j = 0; j <= n; j++) {
            cin >> a[i][j];
        }
    }
}
```

>Далее я реализую первый ход метода Гаусса с помощью все того же вложенного цикла for. Выглядит это все так:

```cpp
void GaussMethod(int n) {

    vector<vector<double>> a(n, vector<double>(n + 1));

    cout << "\nВведите коэффициенты матрицы и свободные члены построчно:\n";
    
    for (int i = 0; i < n; i++) {
        cout << "Уравнение " << i + 1 << ": ";
        for (int j = 0; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        int maxRow = i;
        for (int k = i + 1; k < n; k++) {
            if (abs(a[k][i]) > abs(a[maxRow][i])) {
                maxRow = k;
            }
        }
```

> Далее переставляем строки с помощью функции swap, а также проверяем на вырожденность с помощью условного оператора if:
```cpp
void GaussMethod(int n) {

    vector<vector<double>> a(n, vector<double>(n + 1));

    cout << "\nВведите коэффициенты матрицы и свободные члены построчно:\n";
    
    for (int i = 0; i < n; i++) {
        cout << "Уравнение " << i + 1 << ": ";
        for (int j = 0; j <= n; j++) {
            cin >> a[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        int maxRow = i;
        for (int k = i + 1; k < n; k++) {
            if (abs(a[k][i]) > abs(a[maxRow][i])) {
                maxRow = k;
            }
        }

        swap(a[i], a[maxRow]);

        if (abs(a[i][i]) < 1e-9) {
            cout << "\nСистема не имеет единственного решения (определитель равен 0).\n";
            return;
        }

    }
}
```

> Далее идет один из самых важных и сложных моментов в методе Гаусса. Это обнуление строки под главной диагональю. Я реализовал ее так:

```cpp
for (int k = i + 1; k < n; k++) {
            double factor = a[k][i] / a[i][i];
            for (int j = i; j <= n; j++) {
                a[k][j] -= factor * a[i][j];
            }
        }
```

> Далее у нас идет обратных ход метода Гаусса и наконец вывод ответа на экран!

```cpp
    vector<double> x(n);
    for (int i = n - 1; i >= 0; i--) {
        x[i] = a[i][n];
        for (int j = i + 1; j < n; j++) {
            x[i] -= a[i][j] * x[j];
        }
        x[i] /= a[i][i];
    }

    cout << "\nРешение системы:\n";
    cout << fixed << setprecision(4);
    for (int i = 0; i < n; i++) {
        cout << "x[" << i + 1 << "] = " << x[i] << endl;
    }
```

> Ну что же, я написал функцию метода Гаусса, самое время ее показать целиком.

## Исходный код функции void GaussMethod():
```cpp
void GaussMethod(int n) {

	vector<vector<double>> a(n, vector<double>(n + 1));

	cout << "\nВведите коэффициенты матрицы и свободные члены построчно:\n";

	for (int i = 0; i < n; i++) {
		cout << "Уравнение " << i + 1 << ": ";
		for (int j = 0; j <= n; j++) {
			cin >> a[i][j];
		}
	}

	for (int i = 0; i < n; i++) {
		int maxRow = i;
		for (int k = i + 1; k < n; k++) {
			if (abs(a[k][i]) > abs(a[maxRow][i])) {
				maxRow = k;
			}
		}

		swap(a[i], a[maxRow]);

		if (abs(a[i][i]) < 1e-9) {
			cout << "\nСистема не имеет единственного решения (определитель равен 0).\n";
			return;
		}

		for (int k = i + 1; k < n; k++) {
			double factor = a[k][i] / a[i][i];
			for (int j = i; j <= n; j++) {
				a[k][j] -= factor * a[i][j];
			}
		}
	}

	vector<double> x(n);
	for (int i = n - 1; i >= 0; i--) {
		x[i] = a[i][n];
		for (int j = i + 1; j < n; j++) {
			x[i] -= a[i][j] * x[j];
		}
		x[i] /= a[i][i];
	}

	cout << "\nРешение системы:\n";
	cout << fixed << setprecision(4);
	for (int i = 0; i < n; i++) {
		cout << "x[" << i + 1 << "] = " << x[i] << endl;
	}
}
```

> Что бы мой код корректно работал, осталось добавить функцию метода Гаусса в main:
```cpp
int main()
{
	setlocale(LC_ALL, "Rus");

	int n;
	std::cout << "Введите количество переменных в системе уравнений: ";
	std::cin >> n;

	switch (n)
	{
	case 2:
		system2X2();
		break;
	case 3:
		system3X3();
		break;
	case 4:
		GaussMethod(n);
	default:
		std::cout << "Вы ввели некорректное количество неизвестных переменных!\n";
		break;
	}

	return 0;
}
```

>Теперь, когда мой код готов, я хочу уделить немного времени некоторым нюансам. Во-первых, я хочу добавить в первые две функции, которые решают СЛАУ методом Крамера, решение, когда определитель defA равен нулю. Чтобы в консоль выводилось "Система имеет бесконечное количество решений",  либо "Система не имеет решений".

>Немного разобравшись в этом вопросе я понял, что сделать это можно сравнивая ранг матрицы и расширенной матрицы. Для этого нам понадобиться прямой ход Гаусса, который я уже писал выше. Я напишу функцию void, которая принимает расширенную функцию СЛАУ, а так же n+1 столбцов. Для начала создаем две int переменных, которые будут служить рангом матриц, а также пишем прямой ход Гаусса:

```cpp
void checkDegenerateSystem(std::vector<std::vector<double>> a, int n) {
    int rankA = 0;  // Ранг основной матрицы
    int rankAB = 0; // Ранг расширенной матрицы

    int row = 0;
    for (int col = 0; col < n && row < n; col++) {
        int maxRow = row;
        for (int k = row + 1; k < n; k++) {
            if (std::abs(a[k][col]) > std::abs(a[maxRow][col])) {
                maxRow = k;
            }
        }

        if (std::abs(a[maxRow][col]) < EPS) {
            continue;
        }

        std::swap(a[row], a[maxRow]);

        for (int k = row + 1; k < n; k++) {
            double factor = a[k][col] / a[row][col];
            for (int j = col; j <= n; j++) {
                a[k][j] -= factor * a[row][j];
            }
        }
        row++;
    }
}
```

> Далее считаем ранги по ненулевым строкам и выводим вывод, основанный на теореме Кронекера — Капелли:
```cpp
for (int i = 0; i < n; i++) {
        bool nonZeroA = false;
        for (int j = 0; j < n; j++) {
            if (std::abs(a[i][j]) >= EPS) {
                nonZeroA = true;
                break;
            }
        }
        if (nonZeroA) rankA++;

        // Если в левой части есть ненулевые элементы ИЛИ свободный член не равен нулю
        if (nonZeroA || std::abs(a[i][n]) >= EPS) {
            rankAB++;
        }
    }

    if (rankA < rankAB) {
        std::cout << "Система несовместна (не имеет решений вовсе)!\n";
    }
    else {
        std::cout << "Система имеет бесконечное количество решений!\n";
    }
```

> Собрав все в воедино я получил функцию типа void, которая принимает расширенную матрицу, а так же количество столбцов, увеличенное на 1. Данная функция потребуется мне, как я писал выше, чтобы мои функции с методом Крамера работали полноценно, либо выводили решение, либо писал сообщение о бесконечном количество решений или же об отсутствие этих решений вовсе. Так вся функция выглядит целиком:

## Исходный код функции void checkDegenerateSystem():
```cpp
void checkDegenerateSystem(std::vector<std::vector<double>> a, int n) {
	int rankA = 0;  // Ранг основной матрицы
	int rankAB = 0; // Ранг расширенной матрицы

	int row = 0;
	for (int col = 0; col < n && row < n; col++) {
		int maxRow = row;
		for (int k = row + 1; k < n; k++) {
			if (std::abs(a[k][col]) > std::abs(a[maxRow][col])) {
				maxRow = k;
			}
		}

		if (std::abs(a[maxRow][col]) < EPS) {
			continue;
		}

		std::swap(a[row], a[maxRow]);

		for (int k = row + 1; k < n; k++) {
			double factor = a[k][col] / a[row][col];
			for (int j = col; j <= n; j++) {
				a[k][j] -= factor * a[row][j];
			}
		}
		row++;
	}

	for (int i = 0; i < n; i++) {
		bool nonZeroA = false;
		for (int j = 0; j < n; j++) {
			if (std::abs(a[i][j]) >= EPS) {
				nonZeroA = true;
				break;
			}
		}
		if (nonZeroA) rankA++;

		if (nonZeroA || std::abs(a[i][n]) >= EPS) {
			rankAB++;
		}
	}

	if (rankA < rankAB) {
		std::cout << "Система несовместна (не имеет решений вовсе)!\n";
	}
	else {
		std::cout << "Система имеет бесконечное количество решений!\n";
	}
}

```

> Как интегрировать данную функцию в функции метода Крамера? Все просто. Когда будет проходить проверка на определитель матрицы, если он будет равен нулю, то будет вызываться функция checkDegenerateSystem(), а если нет, то будет выполняться остальная часть кода. Вот как я это сделал в функциях system2X2() и system3X3():

## Для функции system2X2():
```cpp
if (std::abs(detA) < EPS)
    {
        std::vector<std::vector<double>> vec(ROWS, std::vector<double>(COLS));
        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
                vec[i][j] = matrix2x2[i][j];

        checkDegenerateSystem(vec, ROWS);
    }
```

## Для функции system3X3():
```cpp
if (std::abs(detA) < EPS)
    {
        std::vector<std::vector<double>> vec(ROWS, std::vector<double>(COLS));
        for (int i = 0; i < ROWS; i++)
            for (int j = 0; j < COLS; j++)
                vec[i][j] = matrix3x2[i][j];

        checkDegenerateSystem(vec, ROWS);
    }
```

> Также данную функцию я решил добавить и в метод Гаусса. До этого при нулевом определителе, функция писала "Система не имеет единственного решения (определитель равен 0)". После изменений она так же, как и в функциях Крамера, будет писать один из двух вариантов, опираясь на ранги матриц.

## Функция checkDegenerateSystem() в метода Гаусса:
```cpp
if (abs(a[i][i]) < EPS) {
			checkDegenerateSystem(originalA, n);
			return;
```
