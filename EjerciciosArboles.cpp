#include "EjerciciosArboles.h"

// AUXILIARES

//pre recibe dos numeros
//post devuelve el mayor
int mayor(int n, int m) {
	if (n > m) return n;
	else return m;
}

//pre recibe un ab
//post devuelve su altura
int altura(NodoAB* raiz){
	if (raiz == NULL) return 0;
	return 1 + mayor(altura(raiz->izq), altura(raiz->der));
}

//pre recibe dos ab
//post si son iguales retorna true
bool sonIguales(NodoAB* p, NodoAB* q) {
	if (p == NULL && q == NULL) return true;
	if (p == NULL || q == NULL) return false;

	if (p->dato != q->dato) return false;

	return (sonIguales(p->izq, q->izq)&& sonIguales(p->der, q->der));
}

//pre recibe  un nro y un AB
//post si existe un camino con uma devuelve true
bool existeCaminoConSuma(NodoAB* raiz, int sum) { // me falta un caso, no se pq
    if (raiz == nullptr) return sum == 0;
	if (raiz->izq == NULL && raiz->der == NULL) return sum == raiz->dato;
	return existeCaminoConSuma(raiz->izq, sum - raiz->dato) || existeCaminoConSuma(raiz->der, sum - raiz->dato);
}

// PRE: recibe dos listas
// POST: incerta l2 al final de l1
NodoLista* insertarFinal(NodoLista* l1, NodoLista* l2) {
	if (l1 == NULL) return l2;
	if (l2 == NULL) return l1;
	NodoLista* a = l1;
	while (a->sig != NULL) {
		a = a->sig;
	}
	a->sig = l2; 
	return l1;
}//////////////////////////////

bool esArbolBalanceado(NodoAB *raiz) {
	// no entendi
	return false;
}



NodoLista* enNivel(NodoAB *a, int k) {
	if (!a || k <= 0) return NULL;
	else {
		NodoLista* res = new NodoLista;

		if (k > 1) {
			res = enNivel(a->izq, k - 1);
			res = insertarFinal(res, enNivel(a->der, k - 1)); 
		}
		else // k=1
		{
			NodoLista* nodo = new NodoLista;
			nodo->dato = a->dato;
			return nodo;
			delete res;
		}
		return res;
	}	
}

int cantNodosEntreNiveles(NodoAB* a, int desde, int hasta) {
	if (a == NULL || desde > hasta ) return 0;

	if (desde > 1) {
		return cantNodosEntreNiveles(a->izq, desde - 1, hasta - 1) +
			cantNodosEntreNiveles(a->der, desde - 1, hasta - 1);

	}else if (hasta > 1) {
		return cantNodosEntreNiveles(a->izq, desde, hasta - 1) +
			cantNodosEntreNiveles(a->der, desde, hasta - 1) + 1;
	}
}

NodoLista* camino(NodoAB* arbol, int x) {
	if (arbol == NULL) return NULL;

	if (arbol->dato == x) {
		NodoLista* nodo = new NodoLista;
		nodo->dato = x;
		nodo->sig = NULL;
		return nodo;
	}

	NodoLista* subcamino = NULL;

	if (x < arbol->dato)
		subcamino = camino(arbol->izq, x);
	else
		subcamino = camino(arbol->der, x);

	if (subcamino == NULL) return NULL;

	NodoLista* nodo = new NodoLista;
	nodo->dato = arbol->dato;
	nodo->sig = subcamino;
	return nodo;
}


NodoAB* invertirHastak(NodoAB* a, int k){
	// IMPLEMENTAR SOLUCION
	return NULL;
}

//PRE: recibe un ABB
//POST: retorno el nro ma grande
int elMayor(NodoAB* a) {
	// suponemos que no es vacio
	int n = -999;
	while (a->der != NULL) { //avanza a la derecha
		if (a->dato > n) n = a->dato;
		a = a->der;
	}
	return n;
}

void borrarNodoRaiz(NodoAB * & A) {
	// recorre el lado izq y buscar el mas grande para ponerlo de raiz
	if (A->izq == NULL) { // izq null
		NodoAB* aux = A;
		A = A->der;
		delete aux;
	}else{
		//recorrel el lado izq en busca de el mas grande
		// lo q esta a la izq del mismo lo pongo a la derecha de su anterior
		if (A->izq->der == NULL) {
			NodoAB* aux = A;
			A = A->izq;
			A->der = aux->der;
			delete aux;
		}
		else {
			NodoAB* ptr = A->izq;
			bool flag = true;
			int n = 0;
			while (ptr->der != NULL && flag) { //avanza a la derecha
				if (ptr->der->der == NULL) {
					n = ptr->der->dato;
					NodoAB* aux = ptr->der;
					ptr->der = aux->izq;
					delete aux;
					flag = false;
				}else ptr = ptr->der; 
			}
			A->dato = n;
		}
	}
}

bool sumaABB(NodoAB* a, int n){
	// IMPLEMENTAR SOLUCION
	return false;
}

int sucesor(NodoAB* a, int n) {
	if (a == NULL) return -1;
	int x = -1;
	while (a != NULL) {
		if (a->dato > n) {
			x = a->dato;
			a = a->izq;
		}
		else {
			if (a->dato <= n) {
				a = a->der;
			}
		}
	}
	return x;
}

int nivelMasNodos(NodoAB* raiz, int nivelHasta) { // queda ineficiente, pq con la funcion aux recorre el arbol hasta el nivel cada vez
	if (raiz == NULL) return 0;
	if (raiz->izq == NULL && raiz->der == NULL) return 1;

	int nvl = 0;
	int max = 0;

	while (nivelHasta != 0) {
		int cant = cantNodosEntreNiveles(raiz, nivelHasta, nivelHasta);
		if (cant != 0 && cant >= max) { //cant != de 0, pq si no esta en rango la func aux devuelve 0
			nvl = nivelHasta;
			max = cant;
		}
		nivelHasta--;
	}

	return nvl;
}

void borrarPares(NodoAB* & a){  
	// lol
	}

int alturaAG(NodoAG* raiz){
	if (raiz == NULL) return 0;
	return mayor(1 + alturaAG(raiz->ph), alturaAG(raiz->sh));
}

int sumaPorNiveles(NodoAG* raiz){
	if (raiz == NULL) return 0;
	return - raiz->dato + sumaPorNiveles(raiz->sh) - sumaPorNiveles(raiz->ph);
}

bool esPrefijo(NodoAG *a, NodoLista *l){
	if (l == NULL) return true;
	if (a == NULL) return false;

	if (a->dato == l->dato) return esPrefijo(a->ph, l->sig);
	else return esPrefijo(a->sh, l);
}

NodoLista* caminoAG(NodoAG* arbolGeneral, int dato) {
	if (arbolGeneral == NULL) return NULL;

	if (arbolGeneral->dato == dato) {
		NodoLista* nodo = new NodoLista;
		nodo->dato = dato;
		nodo->sig = NULL;
		return nodo;
	}

	NodoLista* camino = caminoAG(arbolGeneral->ph, dato);
	if (camino != NULL) {
		NodoLista* nodo = new NodoLista;
		nodo->dato = arbolGeneral->dato;
		nodo->sig = camino;
		return nodo;
	}
	return caminoAG(arbolGeneral->sh, dato);
}

//PRE: recibe un AG y un nivel
//POT: retorna la cantidad de nodos que el arbol tiene en ese nivel
int cantNodosEnNivelAG(NodoAG* arbol, int nivel) {
	if (arbol == NULL) return 0;

	if (nivel == 1) return 1;
	else {
		int hijos = cantNodosEnNivelAG(arbol->ph, nivel - 1);
		int hermanos = cantNodosEnNivelAG(arbol->sh, nivel);
		return hijos + hermanos;
	}
}


int nivelConMasNodosAG(NodoAG * arbolGeneral) {
	if (arbolGeneral == NULL) return 0;
	if (arbolGeneral->ph == NULL && arbolGeneral->sh == NULL) return 1;

	int alt = alturaAG(arbolGeneral);

	int nvl = 0;
	int max = 0;

	while (alt != 0) {
		int cant = cantNodosEnNivelAG(arbolGeneral, alt);
		if (cant >= max) { //cant != de , pq si no esta en rango la func aux devuelve 0
			nvl = alt;
			max = cant;
		}
		alt--;
	}

	return nvl;
}
