

#include <algorithm>
#include <clocale>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <iterator>
#include <set>
#include <string>

using namespace std;


template <class T>
class UniqueSet
{
	std::set<T> data;

public:
	typedef typename std::set<T>::const_iterator const_iterator;


	UniqueSet() { }
	UniqueSet(std::initializer_list<T> il) : data(il) { }


	const_iterator begin() const { return data.begin(); }
	const_iterator end() const { return data.end(); }


	std::size_t size() const { return data.size(); }
	bool empty() const { return data.empty(); }
	void clear() { data.clear(); }


	bool insert(const T& x) { return data.insert(x).second; }


	bool erase(const T& x) { return data.erase(x) > 0; }

	bool contains(const T& x) const { return data.find(x) != data.end(); }


	bool isDisjoint(const UniqueSet& B) const
	{
		return (*this & B).empty();
	}



	// Об'єднання: A | B
	friend UniqueSet operator | (const UniqueSet& A, const UniqueSet& B)
	{
		UniqueSet R;
		std::set_union(A.begin(), A.end(), B.begin(), B.end(),
			std::inserter(R.data, R.data.begin()));
		return R;
	}

	// Перетин: A & B
	friend UniqueSet operator & (const UniqueSet& A, const UniqueSet& B)
	{
		UniqueSet R;
		std::set_intersection(A.begin(), A.end(), B.begin(), B.end(),
			std::inserter(R.data, R.data.begin()));
		return R;
	}

	// Різниця: A - B (елементи A, яких немає в B)
	friend UniqueSet operator - (const UniqueSet& A, const UniqueSet& B)
	{
		UniqueSet R;
		std::set_difference(A.begin(), A.end(), B.begin(), B.end(),
			std::inserter(R.data, R.data.begin()));
		return R;
	}

	// Симетрична різниця: A ^ B
	friend UniqueSet operator ^ (const UniqueSet& A, const UniqueSet& B)
	{
		UniqueSet R;
		std::set_symmetric_difference(A.begin(), A.end(), B.begin(), B.end(),
			std::inserter(R.data, R.data.begin()));
		return R;
	}

	// ---------- Відношення між множинами ----------

	// Рівність: A == B
	friend bool operator == (const UniqueSet& A, const UniqueSet& B)
	{
		return A.data == B.data;
	}

	// Нерівність: A != B
	friend bool operator != (const UniqueSet& A, const UniqueSet& B)
	{
		return !(A == B);
	}

	// Підмножина: A <= B (кожен елемент A належить B)
	friend bool operator <= (const UniqueSet& A, const UniqueSet& B)
	{
		return std::includes(B.begin(), B.end(), A.begin(), A.end());
	}

	// Надмножина: A >= B
	friend bool operator >= (const UniqueSet& A, const UniqueSet& B)
	{
		return B <= A;
	}

	// Власна підмножина: A < B (A <= B і A != B)
	friend bool operator < (const UniqueSet& A, const UniqueSet& B)
	{
		return A <= B && A.size() < B.size();
	}

	// Власна надмножина: A > B
	friend bool operator > (const UniqueSet& A, const UniqueSet& B)
	{
		return B < A;
	}


	friend std::istream& operator >> (std::istream& is, UniqueSet& S)
	{
		long long n;
		if (!(is >> n))
			return is;
		if (n < 0)
		{
			is.setstate(std::ios::failbit);
			return is;
		}
		S.clear();
		for (long long i = 0; i < n; ++i)
		{
			T x;
			if (!(is >> x))
				break;
			S.data.insert(x);
		}
		return is;
	}


	friend std::ostream& operator << (std::ostream& os, const UniqueSet& S)
	{
		os << "{";
		for (const_iterator it = S.begin(); it != S.end(); ++it)
		{
			if (it != S.begin())
				os << ", ";
			os << *it;
		}
		return os << "}";
	}
};


const char* YesNo(bool b)
{
	return b ? "так" : "ні";
}

template <class T>
bool ReadSet(const char* name, UniqueSet<T>& S)
{
	cout << "Введіть множину " << name << " (кількість елементів, потім елементи): ";
	if (!(cin >> S))
	{
		cout << endl << "Помилка введення множини " << name << "!" << endl;
		return false;
	}
	return true;
}

1
template <class T>
bool Demo(const string& typeName)
{
	cout << endl << "=== Множини з елементами типу " << typeName << " ===" << endl;

	UniqueSet<T> A, B;
	if (!ReadSet("A", A) || !ReadSet("B", B))
		return false;

	cout << "Введіть елемент x для перевірки входження: ";
	T x;
	if (!(cin >> x))
	{
		cout << endl << "Помилка введення елемента!" << endl;
		return false;
	}

	cout << endl << "--- Вивід множин ---" << endl;
	cout << "A = " << A << ", |A| = " << A.size() << endl;
	cout << "B = " << B << ", |B| = " << B.size() << endl;

	cout << endl << "--- Операції над множинами ---" << endl;
	cout << "Об'єднання          A | B = " << (A | B) << endl;
	cout << "Перетин             A & B = " << (A & B) << endl;
	cout << "Різниця             A - B = " << (A - B) << endl;
	cout << "Різниця             B - A = " << (B - A) << endl;
	cout << "Симетрична різниця  A ^ B = " << (A ^ B) << endl;

	cout << endl << "--- Відношення між множинами ---" << endl;
	cout << "A == B (рівні):               " << YesNo(A == B) << endl;
	cout << "A != B (не рівні):            " << YesNo(A != B) << endl;
	cout << "A <= B (A - підмножина B):    " << YesNo(A <= B) << endl;
	cout << "A <  B (A - власна підмн. B): " << YesNo(A < B) << endl;
	cout << "A >= B (A - надмножина B):    " << YesNo(A >= B) << endl;
	cout << "A >  B (A - власна надмн. B): " << YesNo(A > B) << endl;
	cout << "A та B не перетинаються:      " << YesNo(A.isDisjoint(B)) << endl;

	cout << endl << "--- Входження елемента x = " << x << " ---" << endl;
	cout << "x належить A: " << YesNo(A.contains(x)) << endl;
	cout << "x належить B: " << YesNo(B.contains(x)) << endl;

	cout << endl << "--- Додавання та видалення елемента x у множині A ---" << endl;
	cout << "Додавання x: " << (A.insert(x) ? "елемент додано" : "елемент уже був у множині") << endl;
	cout << "A = " << A << endl;
	cout << "Повторне додавання x: " << (A.insert(x) ? "елемент додано" : "елемент уже був у множині") << endl;
	cout << "Видалення x: " << (A.erase(x) ? "елемент видалено" : "елемента не було") << endl;
	cout << "A = " << A << endl;

	return true;
}

int main()
{
	setlocale(LC_ALL, "Ukrainian");

	if (!Demo<int>("int"))
		return 1;
	if (!Demo<string>("string"))
		return 1;

	return 0;
}