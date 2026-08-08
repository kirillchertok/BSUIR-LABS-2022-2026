#include <iostream>
#include <string>
#include <Windows.h>


void ContextMenu() {
	system("cls");
	std::cout << "Выберите действие:\n\
1 - Запуск программы\n\
2 - Просмотреть условие\n\
3 - Просмотреть автора\n\
0 - Выйти\n";
}


void Condition() {
	system("cls");
	std::cout << "Создать двумерный динамический массив вещественных чисел. Определить,\n\
встречаются ли среди них элементы с нулевым значением.Если встречаются\n\
такие элементы, то определить их индексы и общее количество.Переставить\n\
элементы этого массива в обратном порядке и вывести на экран.\n\
Использовать функции.\n\n";
	system("pause");
}


void Author() {
	system("cls");
	std::cout << "Выполнил Жалковский Пётр\n\
Группа: 253506\n\n";
	system("pause");
}


int InputMenu() {
	std::string n;

	int i = 0;

	while (1) {
		bool alpha = false;
		i = -1;

		while (1) {
			ContextMenu();
			std::getline(std::cin, n);

			if (n.size() == 0 || n.size() > 5) {
				ContextMenu();
				std::cout << "Ошибка, повторите ввод: ";
			}
			else break;
		}

		for (int i = 0; i < n.size(); i++) {
			if (!isdigit(n[i])) {
				alpha = true;
			}
		}

		if (!alpha) {
			i = std::stoi(n);
			break;
		}
		else {
			ContextMenu();
			std::cout << "Ошибка, повторите ввод: ";
		}

		if (i >= 0 && i <= 3) {
			break;
		}
		else {
			ContextMenu();
			std::cout << "Ошибка, повторите ввод: ";
		}
	}
	return i;
}


int InputArrRows() {
	std::string n;

	int i = 0;

	while (1) {
		bool alpha = false;
		i = -1;

		while (1) {
			std::getline(std::cin, n);

			if (n.size() == 0 || n.size() > 19) {
				system("cls");
				std::cout << "Ошибка, повторите ввод количества строк массива: ";
			}
			else break;
		}

		for (int i = 0; i < n.size(); i++) {
			if (!isdigit(n[i])) {
				alpha = true;
			}
		}

		if (!alpha) {
			i = std::stoi(n);
			break;
		}
		else {
			system("cls");
			std::cout << "Ошибка, повторите ввод количества строк массива: ";
		}
	}
	return i;
}


void CoutRows(int rows) {
	system("cls");
	std::cout << "Количество строк массива: " << rows << "\n";
}


int InputArrCols(int rows) {
	std::string n;

	int i = 0;

	while (1) {
		bool alpha = false;
		i = -1;

		while (1) {
			std::getline(std::cin, n);

			if (n.size() == 0 || n.size() > 19) {
				CoutRows(rows);
				std::cout << "Ошибка, повторите ввод количества столбцов массива: ";
			}
			else break;
		}

		for (int i = 0; i < n.size(); i++) {
			if (!isdigit(n[i])) {
				alpha = true;
			}
		}

		if (!alpha) {
			i = std::stoi(n);
			break;
		}
		else {
			CoutRows(rows);
			std::cout << "Ошибка, повторите ввод количества столбцов массива: ";
		}
	}
	return i;
}


void CoutRowsCols(int rows, int cols) {
	system("cls");
	std::cout << "Количество строк массива: " << rows << "\n";
	std::cout << "Количество столбцов массива: " << cols << "\n";
}


double** InputArr(double** a, int rows, int cols) {
	std::string n;

	double element = 0;

	std::cout << "Введите массив:\n";
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			while (1) {

				bool alpha = false;
				bool dot = false;
				element = -1;

				while (1) {
					int digits = 0;

					std::cin >> n;

					while (n[digits] != '.' && digits < n.size()) {
						if (n[digits] == '-' && digits == 0) {
							digits++;
							continue;
						}

						if (n[digits] == '.') {
							dot = true;
							continue;
						}
						digits++;
					}

					if (digits == 0 || digits > 39) {
						CoutRowsCols(rows, cols);
						std::cout << "Ошибка, повторите ввод массива:\n";
					}
					else break;
				}

				dot = false;

				for (int i = 0; i < n.size(); i++) {
					if (!isdigit(n[i])) {
						alpha = true;
					}

					if (n[i] == '.' && !dot && i != 0) {
						alpha = false;
						dot = true;
					}

					if (n[i] == '-' && i == 0 && n.size() != 1) alpha = false;

					if (n[i] == '.' && n[i - 1] == '-' && i != 0) alpha = true;
				}

				if (!alpha) {
					element = std::stod(n);
					break;
				}
				else {
					CoutRowsCols(rows, cols);
					std::cout << "Ошибка, повторите ввод массива:\n";
				}
			}
			a[i][j] = element;
		}
	}
	return a;
}





void Task4() {
	system("cls");

	std::cout << "Введите количество строк массива: ";
	int rows = InputArrRows();
	while (!rows) {
		system("cls");
		std::cout << "Ошибка, повторите ввод количества строк массива: ";
		rows = InputArrRows();
	}

	std::cout << "Введите количество столбцов массива: ";
	int cols = InputArrCols(rows);
	while (!cols) {
		system("cls");
		std::cout << "Ошибка, повторите ввод количества столбцов массива: ";
		rows = InputArrCols(rows);
	}

	double** a = new double* [rows];

	for (int i = 0; i < rows; i++) {
		a[i] = new double[cols];
	}

	CoutRowsCols(rows, cols);

	a = InputArr(a, rows, cols);
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			std::cout << a[i][j] << '\n';
		}
	}
	int zero_el = 0;
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (a[i][j] == 0) {
				zero_el++;
			}
		}
	}

	int** zero = new int* [zero_el] {};

	for (int i = 0; i < zero_el; i++) {
		zero[i] = new int [2] {};
	}

	int x = 0;
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (a[i][j] == 0) {
				zero[x][0] = i;
				zero[x][1] = j;
				x++;
			}
		}
	}

	std::cout << "Количество нулевых элементов: " << zero_el << "\n";

	std::cout << "Индексы нулевых элементов:\n";
	for (int i = 0; i < zero_el; i++) {
		for (int j = 0; j < 2; j++) {
			std::cout << "[" << zero[i][j] << "]";
		}
		std::cout << "\n";
	}


	std::cout << std::endl;
	for (int i = 0; i < rows; i++) {
		delete[] a[i];
	}
	for (int i = 0; i < zero_el; i++) {
		delete[] zero[i];
	}

	delete[] zero;
	delete[] a;
	std::cout << std::endl << std::endl;
	std::string zxc;
	std::cin >> zxc;
	double eco = std::stod(zxc);
	std::cout << eco;

	system("pause");
}


int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	while (1) {
		ContextMenu();
		int n = InputMenu();
		switch (n) {
		case 1:
			Task4();
			break;
		case 2:
			Condition();
			break;
		case 3:
			Author();
			break;
		case 0:
			return 0;
		default:
			std::cout << "Ошибка, повторите ввод: ";
		}
	}
}