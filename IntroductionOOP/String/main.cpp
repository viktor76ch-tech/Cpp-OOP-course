#include<iostream>
using namespace std;

class String
{
	int size;   //размер строки в Байтах (с учетом NULL - Terminator)
	char* str;  //адрес строки в динамической памяти
	
public:
	int get_sise() const
	{
		return size;
	} 

	const char* get_str() const
	{
		return str;
	}

	char* get_str()
	{
		return str;
	}

	//Constractors:

	explicit String(int size = 80)
	{
		//Конструктор по умолчанию создает пустую строку размером 80 Байт
		this->size = size;
		this->str = new char[size] {};
		cout << "DefaultConstructor:\t" << this << endl;
	}
	String(const char* str)
	{
		//Конструктор преобразования из типа 'const char*' в тип 'String'
		this->size = strlen(str) + 1; // strlen() - возвращает длину строки 
									  //в символах, +1 нужен, чтобы выделилась 
									  // память под NULL - Terminator
		this->str = new char[size] {};
		for (int i = 0; i < size; i++) this->str[i] = str[i];
		cout << "Constructor:\t\t" << this << endl;
	}

	//         Operators
	String& operator=(const String& other)
	{
		//this->str = other.str;   //Shallow copy - Поверхностное копирование
		//---------------------------------------------------------------//
		//0) Проверяем, не является ли принимаемый объект нашим объектом
		if (this == &other)return *this;
		//1) Удаляем старую динамическую память
		delete[] this->str;
		//Deep copy - Побитовое копирование:
		this->size = other.size;
		//2) Выделяем новую динамическую память
		this->str = new char[size] {};
		for (int i = 0; i < size; i++)this->str[i] = other.str[i];
		cout << "CopyAssignment:\t\t" << this << endl;
		return *this;
	}
	char operator[](int i)const
	{
		return str[i];
	}
	char& operator[](int i)
	{
		return str[i];
	}
	// Methods:
	void print()const
	{
		cout << "Size:\t" << size << endl;
		cout << "Str:\t" << str << endl;
	}
	/*friend ostream& operator<<(ostream& os, const String& s)
	{
		return os << s.str;
	}*/
	String(const String& other)
	{
		//Конструктор копирования
		this->size = other.size;
		this->str = new char[size] {};
		for (int i = 0; i < size; i++) this->str[i] = other.str[i];
		cout << "CopyConstructor:\t" << this << endl;
	}
	~String()
	{
		delete[] str;
		str = nullptr;
		size = 0;
		cout << "Destructor:\t\t" << this << endl;
	}
	/*
	-----------------------------------
	Ошибка на этапе выполнения 'Debug Assertion Failed!'
	возникает когда оператор delete[] выполняется 2 раза
	по одному адресу, либо оператору delete[] передается адрес
	статической памяти.
	-----------------------------------
	*/
};

std::ostream& operator<<(std::ostream& os, const String& obj)
{
	return os << obj.get_str();;
}

String operator+(const String& left, const String& right)
{
	String result (left.get_sise() + right.get_sise() - 1);
	for (int i = 0; i < left.get_sise(); i++)
		result[i] = left[i];
		//result.get_str()[i] = left.get_str()[i];
	for (int i = 0; i < right.get_sise(); i++)
		result[i + left.get_sise() - 1] = right[i];
		//result.get_str()[i + left.get_sise() - 1] = right.get_str()[i];
	return result;
}

//#define CONSTRUCTOR_CHECK
void main()
{
	setlocale(LC_ALL, "");

#ifdef CONSTRUCTOR_CHECK

	String str1;
	str1.print();
	
	String str2(5); //Conversion from 'int' to 'String'
	str2.print();

	String str3 = "Hello";
	str3.print();

	cout << str3 << endl;

	String str4 = "World";
	cout << str4 << endl;

	String str5 = str3 + str4;
	cout << str5 << endl;


	String str6 = "Hello";
	cout << str6 << endl;

	String str7 = str6;
	cout << str7 << endl;
#endif // CONSTRUCTOR_CHECK
	String str8 = "Hello";
	cout << str8 << endl;

	String str9;
	str9 = str8;
	cout << str9 << endl;
}