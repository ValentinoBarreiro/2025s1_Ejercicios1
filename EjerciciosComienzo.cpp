#include "EjerciciosComienzo.h"
using namespace std;


// AUXILIARES
//Pre recibe un vector
//post devuelve el largo del mismo
int largoStr(char* str) {
	int largo = 0;
	while (str[largo] != '\0') {
		largo++;
	}
	return largo;
}

//pre recibe un vector
// post devuelve el vector copiado
char* copiarStr(char* str) {
	unsigned int largo = largoStr(str);
	char* copia = new char[largo + 1];
	for (int i = 0; i <= largo; i++) {
		copia[i] = str[i];
	}
	copia[largo] = '\0';
	return copia;
}


//PRE: Recibe do vectore de strings
//POST : compara los vectores en orden ASCII.Si estan bien ordenados, osea que el primero
//va antes en orden alfabetico(ASCII), devuelve TRUE, sino False.
//(sirve solo cuando todas son mayusculas o todas son minusculas)
bool compararStr(char* v1, char* v2) { //si esta ordenado devuelve true
	int i = 0;
	while (v1[i] != '\0' && v2[i] != '\0') {
		if (v1[i] < v2[i]) return true;
		if (v1[i] > v2[i]) return false;
		i++;
	}
	return (largoStr(v1) < largoStr(v2)); // si son iguales, compara longitud
}


///////////////////

int suma(int a, int b) {
	return a + b;
}

void tablaDel(unsigned int tablaDel, unsigned int desde, unsigned int hasta) {
	for (int i = desde; i < hasta + 1; i++) {
		cout << i;
		cout << "*";
		cout << tablaDel;
		cout << "=";
		cout << tablaDel * i;
		if (i != hasta)	cout << ";";
	}
}

void simplificar(int n, int d) {
	int mcd = min(abs(n), abs(d));
	bool flag = true;
	for (int i = mcd; i > 0 && flag; i--) {
		if (d % i == 0 && n % i == 0) {
			mcd = i;
			flag = false;
		};
	};
	if (n < 0 && d < 0) {
		n = n * -1;
		d = d * -1;
	}
	if (d < 0 && n>0) {
		d = d * -1;
		n = n * -1;
	}
	cout << n / mcd << "/" << d / mcd;
}

int ocurrencias123Repetidos(int* vector, int largo) {
	int contador = 0;
	int cant = 0;
	for (int i = 0; i < largo;i++) {
		if (vector[i] == 1 && contador == 0) {
			contador = 1;
		}
		else if (vector[i] == 2 && contador == 1) {
			contador = 2;
		}
		else if (vector[i] == 3 && contador == 2) {
			contador = 0;
			cant++;
		}
		else if (vector[i] != contador) {
			contador = 0;
		}
	}
	return cant;
}

int maximoNumero(unsigned int n) {
	int nro = 0;
	int mayor = -999999;
	for (int i = 0; i < n; i++) {
		cin >> nro;
		if (nro > mayor) {
			mayor = nro;
		}
	}
	return mayor;
}

void ordenarVecInt(int* vec, int largoVec) {
	// intento de insert sort
	for (int i = 1; i < largoVec; i++) {
		int aux = vec[i];
		if (aux < vec[i - 1]) {
			vec[i] = vec[i - 1];
			bool flag = true;
			for (int l = i - 1; l >= 0 && flag; l--) {
				if (aux < vec[l - 1]) {
					vec[l] = vec[l - 1];
				}
				if (aux >= vec[l - 1]) {
					vec[l] = aux;
					flag = false;
				}
				if (l == 0) {
					vec[l] = aux;
				}
			}
		}
	}
}

int* intercalarVector(int* v1, int* v2, int l1, int l2) {
	if (v1 == NULL && v2 == NULL) {
		return NULL;
	}

	int* vec = new int[l1 + l2];
	int i = 0;
	int j = 0;

	while (i < l1 && j <l2) {
		if (v1[i]<v2[j]) {
			vec[i+j] = v1[i];
			i++;
		}
		else {
			vec[i+j] = v2[j];
			j++;
		}
	}

	while (i < l1) {
		vec[i + j] = v1[i];
		i++;
	}
	while (j < l2) {
		vec[i + j] = v2[j];
		j ++;
	}

	return vec;
}

bool subconjuntoVector(int* v1, int* v2, int l1, int l2) {
	bool flag1 = true;
	for (int i = 0; i < l1 && flag1;i++) {
		bool flag2 = true;
		for (int j = 0; j < l2 && flag2; j++) {
			if (v1[i] == v2[j]) {
				flag2 = false;
			}
		}
		if (flag2) {
			flag1 = false;
		}
	}
	return flag1;
}



char* invertirCase(char* str) {
	//+32 //-32
	unsigned int largo = largoStr(str);
	char* copia = new char[largo + 1];
	for (int i = 0; i <= largo; i++) {
		if (str[i] >= 65 && str[i] <= 90) { // para mayus
			copia[i] = str[i] + 32;
		}
		else {
			if (str[i] >= 97 && str[i] <= 122) { // para minus
				copia[i] = str[i] - 32;
			}
			else {
				copia[i] = str[i];
			}
		}
	}
	copia[largo] = '\0';
	return copia;
}

int islas(char** mapa, int col, int fil) {
	// IMPLEMENTAR SOLUCION
	return 0;
}

unsigned int ocurrenciasSubstring(char** vecStr, int largoVecStr, char* substr) {
	int tot = 0;
	for (int i = 0; i < largoVecStr; i++) {
		bool flag = true;
		unsigned int largoVecMat = largoStr(vecStr[i]);
		int k = 0;
		for (int j = 0; j < largoVecMat && flag; j++) {
			if (vecStr[i][j] == substr[k]) {
				k++;
				if (substr[k] == '\0') {
					tot++;
					flag = false;
				}
			}
			else {
				j = j - k;
				k = 0;
			}
		}
	}
	return tot;
}



char** ordenarVecStrings(char** vecStr, int largoVecStr) {
	if (vecStr == NULL) return NULL; 

	char** copia = new char* [largoVecStr];
	for (int i = 0; i < largoVecStr; i++) { // copiar
		copia[i] = copiarStr(vecStr[i]);
	}
	
	for (int i = 1; i < largoVecStr; i++) { // ordenar insert sort
		char* aux = copia[i];
		int j = i - 1;

		while (j >= 0 && !compararStr(copia[j], aux)) {
			copia[j + 1] = copia[j];
			j--;
		}
		copia[j + 1] = aux;
	}
	return copia;
}

char** splitStr(char* str, char separador, int& largoRet) {
	// IMPLEMENTAR SOLUCION
	//primero contar cuantos separadores tengo para crear un array de strings con ese largo


	//ete ahora

	return NULL;
}

void ordenarVecIntMergeSort(int* vector, int largo) {
	// IMPLEMENTAR SOLUCION
}
