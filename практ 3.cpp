#include <iostream>
#include <Windows.h>
#include <iomanip>

using namespace std;

int N;

// Функция для вывода массива
void printMass(int* arr, int n, int m) {
    int* end = arr + n * m - 1;
    for (int* ptr = arr; ptr <= end; ptr++) {
        cout << setw(4) << *ptr << " ";
        if ((ptr - arr + 1) % m == 0)
            cout << '\n';
    }
}

//Проверка числа на наличие в массиве
bool numInMass(int* arr, int size, int number) {
    for (int i = 0; i < size; i++) {
        if (*(arr + i) == number) {
            return true;
        }
    }
    return false;
}

//Генерация случайных чисел в диапазоне [min, max]
int randNum(int min, int max) {
    static bool initialized = false;
    if (!initialized) {
        initialized = true;
    }
    //Генерация псевдослучайного числа
    static unsigned int seed = 0;
    seed = (seed * 1103515245 + 12345) % 2147483648;
    return min + (seed % (max - min + 1));
}

// Функция для заполнения матрицы случайными числами от 1 до N*N
void randMat(int* arr, int n) {
    int totalNumbers = n * n;
    int* randomNumbers = new int[totalNumbers];

    int* numbersPtr = randomNumbers;
    for (int i = 0; i < totalNumbers; i++) {
        int randomNum;
        do {
            randomNum = randNum(1, totalNumbers);
        } while (numInMass(randomNumbers, i, randomNum));
        *numbersPtr = randomNum;
        numbersPtr++;
    }

    // Копируем случайные числа в матрицу
    int* arrPtr = arr;
    for (int i = 0; i < totalNumbers; i++) {
        *arrPtr = *(randomNumbers + i);
        arrPtr++;
    }

    delete[] randomNumbers;
}

//1.1 Заполнение спиралью
void spiralFill(int* arr, int n) {
    HANDLE hStdout;
    COORD destCoord;
    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);

    int totalNumbers = n * n;
    int* randomNumbers = new int[totalNumbers];

    int* numbersPtr = randomNumbers;
    for (int i = 0; i < totalNumbers; i++) {
        int randomNum;
        do {
            randomNum = randNum(1, totalNumbers);
        } while (numInMass(randomNumbers, i, randomNum));
        *numbersPtr = randomNum;
        numbersPtr++;
    }

    int* end = arr + totalNumbers - 1;
    for (int* ptr = arr; ptr <= end; ptr++) {
        *ptr = 0;
    }

    int valueIndex = 0;
    int top = 0, bottom = n - 1, left = 0, right = n - 1;

    destCoord.Y = 3;
    SetConsoleCursorPosition(hStdout, destCoord);

    while (top <= bottom && left <= right) {
        for (int i = left; i <= right; i++) {
            destCoord.X = i * 5 + 5;
            destCoord.Y = top + 3;
            SetConsoleCursorPosition(hStdout, destCoord);
            *(arr + top * n + i) = *(randomNumbers + valueIndex);
            cout << setw(4) << *(randomNumbers + valueIndex);
            cout.flush();
            Sleep(50);
            valueIndex++;
        }
        top++;

        for (int i = top; i <= bottom; i++) {
            destCoord.X = right * 5 + 5;
            destCoord.Y = i + 3;
            SetConsoleCursorPosition(hStdout, destCoord);
            *(arr + i * n + right) = *(randomNumbers + valueIndex);
            cout << setw(4) << *(randomNumbers + valueIndex);
            cout.flush();
            Sleep(50);
            valueIndex++;
        }
        right--;

        if (top <= bottom) {
            for (int i = right; i >= left; i--) {
                destCoord.X = i * 5 + 5;
                destCoord.Y = bottom + 3;
                SetConsoleCursorPosition(hStdout, destCoord);
                *(arr + bottom * n + i) = *(randomNumbers + valueIndex);
                cout << setw(4) << *(randomNumbers + valueIndex);
                cout.flush();
                Sleep(50);
                valueIndex++;
            }
            bottom--;
        }

        if (left <= right) {
            for (int i = bottom; i >= top; i--) {
                destCoord.X = left * 5 + 5;
                destCoord.Y = i + 3;
                SetConsoleCursorPosition(hStdout, destCoord);
                *(arr + i * n + left) = *(randomNumbers + valueIndex);
                cout << setw(4) << *(randomNumbers + valueIndex);
                cout.flush();
                Sleep(50);
                valueIndex++;
            }
            left++;
        }
    }

    delete[] randomNumbers;

    destCoord.X = 0;
    destCoord.Y = n + 5;
    SetConsoleCursorPosition(hStdout, destCoord);
}

//1.2 Заполнение змейкой
void snakeFill(int* arr, int n) {
    HANDLE hStdout;
    COORD destCoord;
    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);

    int totalNumbers = n * n;
    int* randomNumbers = new int[totalNumbers];

    int* numbersPtr = randomNumbers;
    for (int i = 0; i < totalNumbers; i++) {
        int randomNum;
        do {
            randomNum = randNum(1, totalNumbers);
        } while (numInMass(randomNumbers, i, randomNum));
        *numbersPtr = randomNum;
        numbersPtr++;
    }

    int* end = arr + totalNumbers - 1;
    for (int* ptr = arr; ptr <= end; ptr++) {
        *ptr = 0;
    }

    int valueIndex = 0;

    destCoord.Y = n + 8;
    SetConsoleCursorPosition(hStdout, destCoord);

    for (int col = 0; col < n; col++) {
        if (col % 2 == 0) {
            for (int row = 0; row < n; row++) {
                destCoord.X = col * 5 + 5;
                destCoord.Y = row + n + 8;
                SetConsoleCursorPosition(hStdout, destCoord);
                *(arr + row * n + col) = *(randomNumbers + valueIndex);
                cout << setw(4) << *(randomNumbers + valueIndex);
                cout.flush();
                Sleep(50);
                valueIndex++;
            }
        }
        else {
            for (int row = n - 1; row >= 0; row--) {
                destCoord.X = col * 5 + 5;
                destCoord.Y = row + n + 8;
                SetConsoleCursorPosition(hStdout, destCoord);
                *(arr + row * n + col) = *(randomNumbers + valueIndex);
                cout << setw(4) << *(randomNumbers + valueIndex);
                cout.flush();
                Sleep(50);
                valueIndex++;
            }
        }
    }

    delete[] randomNumbers;

    destCoord.X = 0;
    destCoord.Y = 2 * n + 10;
    SetConsoleCursorPosition(hStdout, destCoord);
}

// Функция для копирования матрицы
void copyMat(int* src, int* dest, int n) {
    int* srcEnd = src + n * n - 1;
    int* destPtr = dest;

    for (int* srcPtr = src; srcPtr <= srcEnd; srcPtr++) {
        *destPtr = *srcPtr;
        destPtr++;
    }
}

// 2.1 Перестановка блоков матрицы по схеме А
void swapA(int* arr, int n) {
    int half = n / 2;
    int* tempArr = new int[n * n];
    copyMat(arr, tempArr, n);

    for (int i = 0; i < half; i++) {
        for (int j = 0; j < half; j++) {
            *(arr + i * n + j) = *(tempArr + (i + half) * n + j);
            *(arr + i * n + (j + half)) = *(tempArr + i * n + j);
            *(arr + (i + half) * n + (j + half)) = *(tempArr + i * n + (j + half));
            *(arr + (i + half) * n + j) = *(tempArr + (i + half) * n + (j + half));
        }
    }

    delete[] tempArr;
}

// 2.2 Перестановка блоков матрицы по схеме B
void swapB(int* arr, int n) {
    int half = n / 2;
    int* tempArr = new int[n * n];
    copyMat(arr, tempArr, n);

    for (int i = 0; i < half; i++) {
        for (int j = 0; j < half; j++) {
            *(arr + i * n + j) = *(tempArr + (i + half) * n + (j + half));
            *(arr + i * n + (j + half)) = *(tempArr + (i + half) * n + j);
            *(arr + (i + half) * n + (j + half)) = *(tempArr + i * n + j);
            *(arr + (i + half) * n + j) = *(tempArr + i * n + (j + half));
        }
    }

    delete[] tempArr;
}

// 2.3 Перестановка блоков матрицы по схеме C
void swapC(int* arr, int n) {
    int half = n / 2;
    int* tempArr = new int[n * n];
    copyMat(arr, tempArr, n);

    for (int i = 0; i < half; i++) {
        for (int j = 0; j < half; j++) {
            *(arr + i * n + j) = *(tempArr + (i + half) * n + j);
            *(arr + i * n + (j + half)) = *(tempArr + (i + half) * n + (j + half));
            *(arr + (i + half) * n + (j + half)) = *(tempArr + i * n + (j + half));
            *(arr + (i + half) * n + j) = *(tempArr + i * n + j);
        }
    }

    delete[] tempArr;
}

// 2.4 Перестановка блоков матрицы по схеме D
void swapD(int* arr, int n) {
    int half = n / 2;
    int* tempArr = new int[n * n];
    copyMat(arr, tempArr, n);

    for (int i = 0; i < half; i++) {
        for (int j = 0; j < half; j++) {
            *(arr + i * n + j) = *(tempArr + i * n + (j + half));
            *(arr + i * n + (j + half)) = *(tempArr + i * n + j);
            *(arr + (i + half) * n + (j + half)) = *(tempArr + (i + half) * n + j);
            *(arr + (i + half) * n + j) = *(tempArr + (i + half) * n + (j + half));
        }
    }

    delete[] tempArr;
}

// 3. Сортировка шейкерной сортировкой с использованием указателей
void shakerSort(int* arr, int size) {
    int* left = arr;
    int* right = arr + size - 1;

    while (left <= right) {
        for (int* i = left; i < right; i++) {
            if (*i > *(i + 1)) {
                int temp = *i;
                *i = *(i + 1);
                *(i + 1) = temp;
            }
        }
        right--;
        for (int* i = right; i > left; i--) {
            if (*i < *(i - 1)) {
                int temp = *i;
                *i = *(i - 1);
                *(i - 1) = temp;
            }
        }
        left++;
    }
}

// 4. Изменение элементов матрицы
void changeNum(int* arr, int n, int operation, int value) {
    int* end = arr + n * n - 1;

    for (int* ptr = arr; ptr <= end; ptr++) {
        switch (operation) {
        case 1:
            *ptr -= value;
            break;
        case 2:
            *ptr += value;
            break;
        case 3:
            *ptr *= value;
            break;
        case 4:
            if (value != 0) {
                *ptr /= value;
            }
            break;
        }
    }
}

// 5. Умножение матриц 
void multiplyMat(int* mat1, int* mat2, int n) {
    HANDLE hStdout;
    COORD destCoord;
    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);

    int* result = new int[n * n];
    int* resultEnd = result + n * n - 1;

    for (int* ptr = result; ptr <= resultEnd; ptr++) {
        *ptr = 0;
    }

    system("cls");
    cout << "УМНОЖЕНИЕ МАТРИЦ\n\n";
    cout << "Первая матрица A:\n";
    printMass(mat1, n, n);

    cout << "\nВторая матрица B:\n";
    printMass(mat2, n, n);

    cout << "\nФормула: C[i][j] = СУММ(A[i][k] * B[k][j]) для k от 0 до " << n - 1 << "\n\n";

    // Визуализация умножения
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << "Вычисляем элемент C[" << i << "][" << j << "]:\n";
            cout << "C[" << i << "][" << j << "] = ";

            int sum = 0;
            for (int k = 0; k < n; k++) {
                int a = *(mat1 + i * n + k);
                int b = *(mat2 + k * n + j);
                int product = a * b;

                cout << a << " * " << b;
                if (k < n - 1) {
                    cout << " + ";
                }

                sum += product;

                Sleep(100);
            }

            cout << " = " << sum << "\n";

            *(result + i * n + j) = sum;

            cout << "\nТекущее состояние матрицы C:\n";
            for (int row = 0; row < n; row++) {
                for (int col = 0; col < n; col++) {
                    int index = row * n + col;
                    if (row < i || (row == i && col <= j)) {
                        cout << setw(4) << *(result + index) << " ";
                    }
                    else {
                        cout << setw(4) << "." << " ";
                    }
                }
                cout << "\n";
            }
            cout << "\n";
            Sleep(300);
        }
    }

    cout << "\nФинальный результат умножения матриц:\n";
    printMass(result, n, n);
}

int main() {
    SetConsoleOutputCP(1251);

    int number;

    while (true) {
        cout << "Введите размер матрицы N (6, 8 или 10): ";
        cin >> N;

        if (N == 6 || N == 8 || N == 10) {
            break;
        }
        else {
            cout << "Неверный размер! Пожалуйста, введите 6, 8 или 10.\n";
        }
    }

    int* matrix = new int[N * N];

    do {
        cout << "1. Заполнение матрицы (спираль и змейка)\n";
        cout << "2. Перестановка блоков матрицы\n";
        cout << "3. Сортировка матрицы\n";
        cout << "4. Изменение элементов матрицы\n";
        cout << "5. Умножение матриц\n";
        cout << "0. Выход\n";
        cout << "\nВыберите задание: ";
        cin >> number;

        switch (number) {
        case 1: {
            system("cls");
            cout << "Заполнение матрицы по спирали случайными числами от 1 до " << N * N << ":\n\n";
            spiralFill(matrix, N);

            cout << "\n\nЗаполнение матрицы змейкой случайными числами от 1 до " << N * N << ":\n\n";
            snakeFill(matrix, N);

            cout << "\n\nИтоговая матрица:\n";
            printMass(matrix, N, N);

            cout << "\nНажмите Enter для продолжения";
            cin.ignore();
            cin.get();
            system("cls");
            break;
        }

        case 2: {
            system("cls");
            cout << "Исходная матрица:\n";
            printMass(matrix, N, N);

            int* copyA = new int[N * N];
            int* copyB = new int[N * N];
            int* copyC = new int[N * N];
            int* copyD = new int[N * N];

            copyMat(matrix, copyA, N);
            copyMat(matrix, copyB, N);
            copyMat(matrix, copyC, N);
            copyMat(matrix, copyD, N);

            cout << "\n\nСхема A (1=>2=>3=>4=>1):\n";
            swapA(copyA, N);
            printMass(copyA, N, N);

            cout << "\nСхема B (1<=>3, 2<=>4):\n";
            swapB(copyB, N);
            printMass(copyB, N, N);

            cout << "\nСхема C (1<=>4, 2<=>3):\n";
            swapC(copyC, N);
            printMass(copyC, N, N);

            cout << "\nСхема D (1<=>2, 3<=>4):\n";
            swapD(copyD, N);
            printMass(copyD, N, N);

            delete[] copyA;
            delete[] copyB;
            delete[] copyC;
            delete[] copyD;

            cout << "\nНажмите Enter для продолжения";
            cin.ignore();
            cin.get();
            system("cls");
            break;
        }

        case 3: {
            system("cls");
            cout << "Матрица до сортировки:\n";
            printMass(matrix, N, N);

            int* tempArray = new int[N * N];
            copyMat(matrix, tempArray, N);

            shakerSort(tempArray, N * N);

            copyMat(tempArray, matrix, N);

            delete[] tempArray;

            cout << "\nМатрица после сортировки:\n";
            printMass(matrix, N, N);

            cout << "\nНажмите Enter для продолжения";
            cin.ignore();
            cin.get();
            system("cls");
            break;
        }

        case 4: {
            system("cls");
            cout << "Текущая матрица:\n";
            printMass(matrix, N, N);

            int operation;
            cout << "\nВыберите операцию:\n";
            cout << "1 - Вычитание\n";
            cout << "2 - Сложение\n";
            cout << "3 - Умножение\n";
            cout << "4 - Деление\n";
            cout << "Ваш выбор: ";
            cin >> operation;

            if (operation < 1 || operation > 4) {
                cout << "Неверный выбор операции!\n";
            }
            else {
                int value;
                cout << "Введите число: ";
                cin >> value;

                if (operation == 4 && value == 0) {
                    cout << "Ошибка: деление на ноль!\n";
                }
                else {
                    changeNum(matrix, N, operation, value);
                    cout << "\nМатрица после изменения:\n";
                    printMass(matrix, N, N);
                }
            }

            cout << "\nНажмите Enter для продолжения";
            cin.ignore();
            cin.get();
            system("cls");
            break;
        }

        case 5: {
            system("cls");
            cout << "ЗАДАНИЕ 5: УМНОЖЕНИЕ МАТРИЦ\n\n";

            int* matrix2 = new int[N * N];

            randMat(matrix2, N);

            cout << "Матрица A (из предыдущих заданий):\n";
            printMass(matrix, N, N);

            cout << "\nМатрица B (новая матрица):\n";
            printMass(matrix2, N, N);

            cout << "\nНажмите Enter для начала умножения матриц";
            cin.ignore();
            cin.get();

            multiplyMat(matrix, matrix2, N);

            delete[] matrix2;

            cout << "\nНажмите Enter для продолжения";
            cin.ignore();
            cin.get();
            system("cls");
            break;
        }

        case 0:
            cout << "Выход из программы\n";
            break;

        default:
            cout << "Неверный выбор! Попробуйте снова.\n";
            break;
        }

    } while (number != 0);

    delete[] matrix;

    return 0;
}