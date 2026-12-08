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

> Чтобы закончить работу с кодом, нужно провести тесты, которые покажут способность кода выполнять заданные ему функции. Также, к моему удивлению, я обнаружил, что функция метода Гаусса может решать не только матрицу 4 порядка, но и выше. Фактически, у нее нету предела, а значит стоит поменять функцию main. Но так как я начинал с метода Крамера, да и сам проект называется метод Крамера, то я не уберу его с проекта, оставлю решение 3-4 порядка матрицы на нем, а остальное пусть решает метод Гаусса. Вот так я поменял функцию main и это последнее изменение перед тестами!

## Исходный код функции main():
```cpp
int main()
{
	setlocale(LC_ALL, "Rus");

	int n;
	std::cout << "Введите количество переменных в системе уравнений: ";
	std::cin >> n;

	if (n <= 1) {
		std::cout << "Вы ввели некорекктное количество неизвсетных переменных!\n";
	}
	else
	{
		switch (n)
		{
		case 2:
			system2X2();
			break;
		case 3:
			system3X3();
			break;
		default:
			GaussMethod(n);
			break;
		}
	}
	return 0;
}
```

## Тестирование кода!

> Пришло время протестировать каждый случай, который может случиться во время использования программы. Для каждой функции будет три проверки. На верный расчет, на бесконечное и на нулевое количество решений. А также проверю, что будет, если ввести некорректное количество неизвестных переменных.

<details>
<summary><b>Тест 1:</b> Проверка некорректной размерности (<code>n ≤ 1</code>) — ✅</summary>
<br>

* **Ввод:** `1` (или `0`, `-5`)
* **Ожидаемый результат:** `Вы ввели некорректное количество неизвестных переменных!`

<img width="685" height="54" alt="Снимок экрана 2026-12-08 191952" src="https://github.com/user-attachments/assets/8eb853c6-5ec5-404b-abb5-539100faa8f1" />

</details>

---

### Метод Крамера (`2 × 2`)

<details>
<summary><b>Тест 2:</b> Система 2×2 — единственное решение — ✅</summary>
<br>

* **Уравнения:** `2x₁ + 3x₂ = 8`, `5x₁ - x₂ = 3`
* **Ответ:** `x1 = 1.0000`, `x2 = 2.0000`

<img width="635" height="236" alt="Снимок экрана 2026-12-08 192728" src="https://github.com/user-attachments/assets/32948981-6fbf-496d-8554-fbddab240df3" />

</details>

<details>
<summary><b>Тест 3:</b> Система 2×2 — бесконечно много решений — ✅</summary>
<br>

* **Уравнения:** `x₁ + 2x₂ = 5`, `2x₁ + 4x₂ = 10`

<img width="655" height="196" alt="Снимок экрана 2026-12-08 193120" src="https://github.com/user-attachments/assets/1277bcab-8a59-4fdf-8256-3d0c58f7abb8" />


</details>

<details>
<summary><b>Тест 4:</b> Система 2×2 — нет решений — ✅</summary>
<br>

* **Уравнения:** `x₁ + 2x₂ = 5`, `2x₁ + 4x₂ = 11`

<img width="634" height="195" alt="Снимок экрана 2026-12-08 193242" src="https://github.com/user-attachments/assets/bee70d5a-f4be-4ace-a35e-6e56d8b06cb5" />

</details>

---

### Метод Крамера (`3 × 3`)

<details>
<summary><b>Тест 5:</b> Система 3×3 — единственное решение — ✅</summary>
<br>

* **Ввод:** `2 1 -1 8` | `-3 -1 2 -11` | `-2 1 2 -3`
* **Ответ:** `x1 = 2.0000`, `x2 = 3.0000`, `x3 = -1.0000`

<img width="639" height="402" alt="Снимок экрана 2026-12-08 193637" src="https://github.com/user-attachments/assets/1a8100ba-bb47-42a5-8f6c-53d600543f86" />

</details>

<details>
<summary><b>Тест 6:</b> Система 3×3 — бесконечно много решений — ✅</summary>
<br>

* **Ввод:** `1 2 3 6` | `2 4 6 12` | `3 6 9 18`

<img width="647" height="326" alt="Снимок экрана 2026-12-08 193810" src="https://github.com/user-attachments/assets/33dd2adc-9367-4661-b10e-ebbd95a2b2a0" />

</details>

<details>
<summary><b>Тест 7:</b> Система 3×3 — нет решений — ✅</summary>
<br>

* **Ввод:** `1 1 1 2` | `1 1 1 5` | `2 3 4 10`

<img width="631" height="335" alt="Снимок экрана 2026-12-08 193927" src="https://github.com/user-attachments/assets/ed415373-dafe-4ebe-813c-c7f3adfa8326" />

</details>

---

### Метод Гаусса (`n ≥ 4`)

<details>
<summary><b>Тест 8:</b> Система 4×4 — единственное решение (перестановка строк) — ✅</summary>
<br>

* **Ввод:** `0 2 1 -1 1` | `3 -1 2 1 10` | `1 1 -1 2 6` | `2 3 1 -1 7`
* **Ответ:** `x[1] = 2.0000`, `x[2] = 1.0000`, `x[3] = 1.0000`, `x[4] = 2.0000`

<img width="199" height="611" alt="Снимок экрана 2026-12-08 194128" src="https://github.com/user-attachments/assets/bd650bf1-57ba-4397-93c2-dca4c15d2680" />

</details>

<details>
<summary><b>Тест 9:</b> Система 4×4 — бесконечно много решений — ✅</summary>
<br>

* **Ввод:** `1 1 1 1 4` | `2 2 2 2 8` | `1 -1 1 -1 0` | `3 1 3 1 8`

<img width="688" height="560" alt="Снимок экрана 2026-12-08 194341" src="https://github.com/user-attachments/assets/30dcda53-1d87-4531-a5d9-d6dac7bf9a20" />

</details>

<details>
<summary><b>Тест 10:</b> Система 4×4 — нет решений — ✅</summary>
<br>

* **Ввод:** `1 2 3 4 10` | `2 4 6 8 25` | `1 0 1 0 2` | `0 1 0 1 3`

<img width="695" height="561" alt="Снимок экрана 2026-12-08 194514" src="https://github.com/user-attachments/assets/37ba2741-f33c-453c-9c53-7a5088db3283" />

</details>
