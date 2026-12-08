#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>
#include <vector>

const double EPS = 1e-9;

using namespace std;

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

void system2X2()
{
	const int ROWS = 2;
	const int COLS = 3;
	double x1, x2;

	double matrix2x2[ROWS][COLS];
	std::string ans[COLS]{ "коэффициент x1 ", "коэффициент x2 ", "свободный член " };

	for (int i{ 0 }; i < ROWS; i++)
	{
		for (int j{ 0 }; j < COLS; j++)
		{
			std::cout << "Введите " << ans[j] << i + 1 << "-го уравнения: ";
			std::cin >> matrix2x2[i][j];
		}
	}

	double detA = matrix2x2[0][0] * matrix2x2[1][1] - matrix2x2[0][1] * matrix2x2[1][0];

	if (std::abs(detA) < EPS)
	{
		std::vector<std::vector<double>> vec(ROWS, std::vector<double>(COLS));
		for (int i = 0; i < ROWS; i++)
			for (int j = 0; j < COLS; j++)
				vec[i][j] = matrix2x2[i][j];

		checkDegenerateSystem(vec, ROWS);
	}
	else
	{
		x1 = (matrix2x2[0][2] * matrix2x2[1][1] - matrix2x2[0][1] * matrix2x2[1][2]) / detA;
		x2 = (matrix2x2[0][0] * matrix2x2[1][2] - matrix2x2[0][2] * matrix2x2[1][0]) / detA;

		std::cout << std::fixed << std::setprecision(4);
		std::cout << "Корни системы равны:\n"
			<< "x1 = " << x1 << "\n"
			<< "x2 = " << x2 << "\n";
	}
}

void system3X3()
{
	const int ROWS = 3;
	const int COLS = 4;
	double x1, x2, x3;

	double matrix3x2[ROWS][COLS];
	std::string ans[COLS]{ "коэффициент x1 ", "коэффициент x2 ", "коэффициент x3 ", "свободный член " };

	for (int i{ 0 }; i < ROWS; i++)
	{
		for (int j{ 0 }; j < COLS; j++)
		{
			std::cout << "Введите " << ans[j] << i + 1 << "-го уравнения: ";
			std::cin >> matrix3x2[i][j];
		}
	}

	double detA =
		(matrix3x2[0][0] * matrix3x2[1][1] * matrix3x2[2][2] +
			matrix3x2[0][1] * matrix3x2[1][2] * matrix3x2[2][0] +
			matrix3x2[0][2] * matrix3x2[1][0] * matrix3x2[2][1]) -
		(matrix3x2[0][2] * matrix3x2[1][1] * matrix3x2[2][0] +
			matrix3x2[0][0] * matrix3x2[1][2] * matrix3x2[2][1] +
			matrix3x2[0][1] * matrix3x2[1][0] * matrix3x2[2][2]);

	if (std::abs(detA) < EPS)
	{
		std::vector<std::vector<double>> vec(ROWS, std::vector<double>(COLS));
		for (int i = 0; i < ROWS; i++)
			for (int j = 0; j < COLS; j++)
				vec[i][j] = matrix3x2[i][j];

		checkDegenerateSystem(vec, ROWS);
	}
	else
	{
		x1 =
			((matrix3x2[0][3] * matrix3x2[1][1] * matrix3x2[2][2] +
				matrix3x2[0][1] * matrix3x2[1][2] * matrix3x2[2][3] +
				matrix3x2[0][2] * matrix3x2[1][3] * matrix3x2[2][1]) -
				(matrix3x2[0][2] * matrix3x2[1][1] * matrix3x2[2][3] +
					matrix3x2[0][3] * matrix3x2[1][2] * matrix3x2[2][1] +
					matrix3x2[0][1] * matrix3x2[1][3] * matrix3x2[2][2])) / detA;

		x2 =
			((matrix3x2[0][0] * matrix3x2[1][3] * matrix3x2[2][2] +
				matrix3x2[0][3] * matrix3x2[1][2] * matrix3x2[2][0] +
				matrix3x2[0][2] * matrix3x2[1][0] * matrix3x2[2][3]) -
				(matrix3x2[0][2] * matrix3x2[1][3] * matrix3x2[2][0] +
					matrix3x2[0][0] * matrix3x2[1][2] * matrix3x2[2][3] +
					matrix3x2[0][3] * matrix3x2[1][0] * matrix3x2[2][2])) / detA;

		x3 =
			((matrix3x2[0][0] * matrix3x2[1][1] * matrix3x2[2][3] +
				matrix3x2[0][1] * matrix3x2[1][3] * matrix3x2[2][0] +
				matrix3x2[0][3] * matrix3x2[1][0] * matrix3x2[2][1]) -
				(matrix3x2[0][3] * matrix3x2[1][1] * matrix3x2[2][0] +
					matrix3x2[0][0] * matrix3x2[1][3] * matrix3x2[2][1] +
					matrix3x2[0][1] * matrix3x2[1][0] * matrix3x2[2][3])) / detA;

		std::cout << std::fixed << std::setprecision(4);
		std::cout << "Корни системы равны:\n"
			<< "x1 = " << x1 << "\n"
			<< "x2 = " << x2 << "\n"
			<< "x3 = " << x3 << "\n";
	}
}


void GaussMethod(int n) {

	vector<vector<double>> a(n, vector<double>(n + 1));

	cout << "\nВведите коэффициенты матрицы и свободные члены построчно:\n";

	for (int i = 0; i < n; i++) {
		cout << "Уравнение " << i + 1 << ": ";
		for (int j = 0; j <= n; j++) {
			cin >> a[i][j];
		}
	}

	vector<vector<double>> originalA = a;

	for (int i = 0; i < n; i++) {
		int maxRow = i;
		for (int k = i + 1; k < n; k++) {
			if (abs(a[k][i]) > abs(a[maxRow][i])) {
				maxRow = k;
			}
		}

		swap(a[i], a[maxRow]);

		if (abs(a[i][i]) < EPS) {
			checkDegenerateSystem(originalA, n);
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

int main()
{
	setlocale(LC_ALL, "Rus");

	int n;
	std::cout << "Введите количество переменных в системе уравнений: ";
	std::cin >> n;

	if (n <= 1) {
		std::cout << "Вы ввели некорректное количество неизвестных переменных!\n";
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
