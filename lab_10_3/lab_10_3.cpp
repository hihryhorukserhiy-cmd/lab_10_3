#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <Windows.h>

using namespace std;
struct Note
{
	string name;
	string surname;	
	unsigned number;
	unsigned birthday[3];
};

void Create(Note*& p, const int N);
void Print(Note* p, const int N);
void Append(Note*& p, int& N);
void PrintSearch(Note* p, const int N, const unsigned month);
void SaveToFile(Note* p, const int N, const string& filename);
void LoadFromFile(Note*& p, int& N, const string& filename);
void CleanFile(Note*& p, int& N, const string& filename);
int GetSafeInt();


int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	int N = 0;
	Note* p = nullptr;
	string filename = "friends.txt";
	

	int menu;
	do
	{
		cout << "\nМеню:" << endl;
		cout << "[1] Створити новий список" << endl;
		cout << "[2] Переглянути список" << endl;
		cout << "[3] Поповнити список" << endl;
		cout << "[4] Знайти людину за місяцем народження" << endl;
		cout << "[5] Запис даних у файл" << endl;
		cout << "[6] Зчитування даних із файлу" << endl;
		cout << "[7] Очистити Файл" << endl;
		cout << "[0] Вихід" << endl;
		cout << "Введіть значення: ";
		menu = GetSafeInt();
		cout << endl;
		

		switch (menu)
		{
		case 1:
			cout << "Введіть кількість людей: ";
			N = GetSafeInt();	
			if (p) delete[] p;	
			p = new Note[N];
			Create(p, N);
			break;

		case 2:
			if (N > 0) Print(p, N);
			else cout << "Дані відсутні." << endl;
			break;

		case 3:
			Append(p, N);
			break;

		case 4:
		{
			cout << "Введіть місяць народження (1-12): ";
			int m = GetSafeInt();
			if (m < 1 || m > 12) {
				cout << "Невірне значення місяця." << endl;
			}
			else if (p)
			{
				PrintSearch(p, N, m);
			}
			else
				cout << "Дані відсутні." << endl;
			break;
		}

		case 5:
			SaveToFile(p, N, filename);
			break;

		case 6:
			LoadFromFile(p, N, filename);
			break;
		case 7:
			char confirm;
			cout << "Ви впевнені, що хочете видалити усі записи з файлу? (y/n): ";
			cin >> confirm;
			if (confirm == 'y' || confirm == 'Y') CleanFile(p, N, filename);
			else cout << "Скасовано." << endl;
			break;
		case 0:
			break;
		default:
			cout << "Ви ввели невірне значення" << endl;


		}
	} while (menu != 0);

	delete[] p;
	return 0;
}

int GetSafeInt() {
	int value;
	while (!(cin >> value)) {
		cout << "Помилка! Введіть число: ";
		cin.clear();
		cin.ignore(10000, '\n');
	}
	return value;
}

void Create(Note*& p, const int N)
{
	for (int i = 0; i < N; i++)
	{
		cout << "Введіть дані для людини # " << i + 1 << ":" << endl;
		cin.ignore(10000, '\n');
		cout << "Ім'я: "; getline(cin, p[i].name);
		cout << "Прізвище: "; getline(cin, p[i].surname);
		cout << "Номер телефону: "; cin >> p[i].number;
		cout << "Дата народження:" << endl;
		cout << "День: "; cin >> p[i].birthday[0];
		cout << "Місяць: "; cin >> p[i].birthday[1];
		cout << "Рік: "; cin >> p[i].birthday[2];
	}
}

void Print(Note* p, const int N)
{
	cout << "\n" << string(75, '=') << endl;
	cout << "| # |   Ім'я   |   Прізвище   |   Номер телефону   |   Дата народження:   |" << endl;
	cout << string(75, '-') << endl;

	for (int i = 0; i < N; i++)
	{
		cout << "|" << setw(3) << i + 1
			<< "|" << setw(10) << p[i].name
			<< "|" << setw(14) << p[i].surname
			<< "|" << setw(20) << p[i].number
			<< "|" << setw(14) << p[i].birthday[0] << "."
			<< p[i].birthday[1] << "."
			<< p[i].birthday[2] << "|" << endl;



	}
}

void Append(Note*& p, int& N)
{
	Note* temp = new Note[N + 1];
	for (int i = 0; i < N; i++) temp[i] = p[i];

	cin.ignore(10000, '\n');
	cout << "--- Додавання нового списку ---" << endl;
	cout << "Ім'я: "; getline(cin, temp[N].name);
	cout << "Прізвище: "; getline(cin, temp[N].surname);
	cout << "Номер телефону: "; cin >> temp[N].number;	
	cout << "Дата народження:" << endl;
	cout << "День: ";   temp[N].birthday[0] = GetSafeInt();
	cout << "Місяць: "; temp[N].birthday[1] = GetSafeInt();	
	cout << "Рік: ";    temp[N].birthday[2] = GetSafeInt();

	delete[] p;
	p = temp;
	N++;
	cout << "Новий запис додано!" << endl;	
}


void PrintSearch(Note* p, const int N, const unsigned month)
{
	bool found = false;
	bool print = false;

	for (int i = 0; i < N; i++)
	{

		if (p[i].birthday[1] == month)
		{
			if (!print)
			{
				cout << "\nРезультати пошуку для місяця " << month << ":" << endl;
				cout << string(75, '=') << endl;
				cout << "| # |   Ім'я   |   Прізвище   |   Номер телефону   |   Дата народження   |" << endl;
				cout << string(75, '-') << endl;
				print = true;
			}

			cout << "|" << setw(3) << i + 1
				<< "|" << setw(10) << p[i].name
				<< "|" << setw(14) << p[i].surname
				<< "|" << setw(20) << p[i].number
				<< "|" << setw(11) << p[i].birthday[0] << "."
				<< p[i].birthday[1] << "."
				<< p[i].birthday[2] << "   |" << endl;
			found = true;
		}
	}

	if (!found)
	{
		cout << "Людей, що народилися у цьому місяці, не знайдено." << endl;
	}
	else
	{
		cout << string(75, '=') << endl;
	}
}




void SaveToFile(Note* p, const int N, const string& filename) {
	ofstream fout(filename); // Без ios::binary
	if (!fout) { cout << "Помилка файлу!" << endl; return; }

	fout << N << endl; // Спочатку записуємо кількість, щоб потім знати скільки читати
	for (int i = 0; i < N; i++) {
		fout << p[i].name << endl;
		fout << p[i].surname << endl;
		fout << p[i].number << endl;
		fout << p[i].birthday[0] << " " << p[i].birthday[1] << " " << p[i].birthday[2] << endl;
	}
	fout.close();
	cout << "Дані збережено у текстовий файл." << endl;
}

void LoadFromFile(Note*& p, int& N, const string& filename) {
	ifstream fin(filename);
	if (!fin) { cout << "Файл не знайдено!" << endl; return; }

	if (p) delete[] p;

	fin >> N;
	fin.ignore(); // Очищуємо буфер після читання числа N
	p = new Note[N];
	for (int i = 0; i < N; i++) {
		getline(fin, p[i].name);
		getline(fin, p[i].surname);
		fin >> p[i].number; // Читаємо номер телефону
		fin >> p[i].birthday[0] >> p[i].birthday[1] >> p[i].birthday[2];
		fin.ignore(); // Очищуємо буфер після чисел
	}
	fin.close();
	cout << "Дані завантажено!" << endl;
}

void CleanFile(Note*& p, int& N, const string& filename)
{
	ofstream fout(filename, ios::trunc);
	if (!fout)
	{
		cout << "Помилка при спробі відкрити файл для очищення!" << endl;
		return;
	}
	fout.close();
	
	if (p)
	{
		delete[] p;
		p = nullptr;
	}
	N = 0;

	cout << "Файл \"" << filename << "\" та поточний список успішно очищено!" << endl;
}

