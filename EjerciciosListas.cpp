#include "EjerciciosListas.h"

// AUXILIARES
	
	//copiar una lista recusrivo
//pre recibe una lita
// posst la copia recurivamente
NodoLista* copiarLista(NodoLista* l) {
	NodoLista* copia = NULL;
	if (l != NULL) {
		copia = new NodoLista;
		copia->dato = l->dato;
		copia->sig = copiarLista(l->sig);
	}
	return copia;
}


////////////////////////////////


NodoLista* invertirParcial(NodoLista* l) {
		if (l->sig == NULL) return NULL;
		

		NodoLista* ptr = l;
		NodoLista* salida = NULL;

		while (ptr->sig != NULL) {
			NodoLista* nuevoNodo = new NodoLista; // crear nuevo nodo
			nuevoNodo->dato = ptr->dato; // ponerle el dato al nuevo nodo
			nuevoNodo->sig = salida;  // que nuevo nodo apunte al primer termino de lista salida 
			salida = nuevoNodo;       // metemos en nuevo nodo al ppio de lista salida
			ptr = ptr->sig;         // +1 el puntero
		}
		
		return salida;
	}


void eliminarNesimoDesdeElFinal(NodoLista*& lista, int &n) {
	if (lista != NULL) {
		eliminarNesimoDesdeElFinal(lista->sig, n); //llama recursivo hasta el ultimo nodo
		n--; 

		if (n == 0) { // vuelve en las llamadas recursivas hata q el contador n se acabe (osea que llego a la posocion)
			NodoLista* a = lista;
			lista = lista->sig;
			delete a;
		}
	}
	
}

NodoLista* listaOrdenadaInsertionSort(NodoLista* l) {
	if (l == NULL || l->sig == NULL) return copiarLista(l);

	NodoLista* lista = copiarLista(l);
	NodoLista* ordenada = NULL;


	while (lista != NULL) {
		NodoLista* ptr = lista;
		lista = lista->sig;

		if (ordenada == NULL || ptr->dato < ordenada->dato) {
			ptr->sig = ordenada;
			ordenada = ptr;
		}else {
			NodoLista* a = ordenada;
			while (a->sig != NULL && a->sig->dato < ptr->dato) {
				a = a->sig;
			}
			ptr->sig = a->sig;
			a->sig = ptr;
		}
	}

	return ordenada;
}

void listaOrdenadaSelectionSort(NodoLista*& l){
	if (l == NULL || l->sig == NULL) return;

	NodoLista* lista = l; // copia de l, para que al recorrer no quede nula la lista

	while (lista != NULL) { // recorre la lista

		NodoLista* min = lista; 
		NodoLista* act = lista->sig;

		while (act != NULL) { //recorre lo nro que quedan bucando al menor
			if (act->dato < min->dato) min = act;
			act = act->sig;
		}

		int a = lista->dato; //cambia el menor por el que esta parado al lista
		lista->dato = min->dato;
		min->dato = a;

		lista = lista->sig;
	}
}

NodoLista* intercalarIter(NodoLista* l1, NodoLista* l2) {
	if (l1 == NULL && l2 == NULL) return NULL;

	NodoLista* nueva = new NodoLista;
	NodoLista* ptr = nueva;

	while (l1 != NULL && l2 != NULL) {

		NodoLista* nuevoNodo = new NodoLista;
		if (l1->dato <= l2->dato) {
			nuevoNodo->dato = l1->dato;
			nuevoNodo->sig = NULL;
			ptr->sig = nuevoNodo;
			l1 = l1->sig;
		}
		else { // l1->dato > l2->dato)
			nuevoNodo->dato = l2->dato;
			nuevoNodo->sig = NULL;
			ptr->sig = nuevoNodo;
			l2 = l2->sig;
		}
		ptr = ptr->sig;
	}

	while (l1 != NULL) {
		NodoLista* nuevoNodo = new NodoLista;
		nuevoNodo->dato = l1->dato;
		nuevoNodo->sig = NULL;
		ptr->sig = nuevoNodo;
		l1 = l1->sig;
		ptr = ptr->sig;
	}
	while (l2 != NULL) {
		NodoLista* nuevoNodo = new NodoLista;
		nuevoNodo->dato = l2->dato;
		nuevoNodo->sig = NULL;
		ptr->sig = nuevoNodo;
		l2 = l2->sig;
		ptr = ptr->sig;
	}

	NodoLista* aux = nueva;  //
	nueva = nueva->sig;
	delete aux;
	return nueva;
}

NodoLista* intercalarRec(NodoLista* l1, NodoLista* l2){
	if (l1 == NULL) return copiarLista(l2);
	if (l2 == NULL) return copiarLista(l1);

	NodoLista* lista = NULL;

	if (l1->dato <= l2->dato) {
		NodoLista* nodo = new NodoLista;
		nodo->dato = l1->dato;
		lista = nodo;
		lista->sig = intercalarRec(l1->sig, l2);
	}
	else { // l1 > l2 
		NodoLista* nodo = new NodoLista;
		nodo->dato = l2->dato;
		lista = nodo;
		lista->sig = intercalarRec(l1, l2->sig);
	}
	return lista;
}

NodoLista* insComFin(NodoLista* l, int x){
	// IMPLEMENTAR SOLUCION
	return NULL;
}

NodoLista* exor(NodoLista* l1, NodoLista* l2){  // hacerlo rec
	if (l1 == NULL && l2 == NULL) return NULL;

	NodoLista* nueva = new NodoLista;
	NodoLista* ptr = nueva;

	while (l1 != NULL && l2 != NULL){

		if (l1->dato == l2->dato) { //caso a saltear 
			
			int nro2 = l2->dato; //caso igual al siguiente l2
			while (l2->sig != NULL && l2->sig->dato == nro2) {
				l2 = l2->sig;
			}
			int nro1 = l1->dato; //caso igual al siguiente l1
			while (l1->sig != NULL && l1->sig->dato == nro1) {
				l1 = l1->sig;
			}
			l1 = l1->sig;
			l2 = l2->sig;
		}

		else if (l1->dato < l2->dato) { //caso a agregar l1
			NodoLista* nuevoNodo = new NodoLista;
			nuevoNodo->dato = l1->dato;
			nuevoNodo->sig = NULL;
			ptr->sig = nuevoNodo;
		
			int nro1 = l1->dato; //caso igual al siguiente l1
			while (l1->sig != NULL && l1->sig->dato == nro1) {
				l1 = l1->sig;
			}
			l1 = l1->sig;
			ptr = ptr->sig;
		}
		else if (l1->dato > l2->dato) { //caso a agregar l2
			NodoLista* nuevoNodo = new NodoLista;
			nuevoNodo->dato = l2->dato;
			nuevoNodo->sig = NULL;
			ptr->sig = nuevoNodo;

			int nro2 = l2->dato; //caso igual al siguiente l2
			while (l2->sig != NULL && l2->sig->dato == nro2) {
				l2 = l2->sig;
			}
			l2 = l2->sig;
			ptr = ptr->sig;
		}
	}

	// termine una lista, tengo q mechar la otra
	while (l1 != NULL) { // el resto de la lista l1
			NodoLista* nuevoNodo = new NodoLista;
			nuevoNodo->dato = l1->dato;
			nuevoNodo->sig = NULL;
			ptr->sig = nuevoNodo;

			ptr = ptr->sig;
		
			int nro = l1->dato; 
			while (l1->sig != NULL && l1->sig->dato==nro) {
				l1 = l1->sig;
			}
		l1 = l1->sig;
	}

	while (l2 != NULL) { // el resto de la lista l2
			NodoLista* nuevoNodo = new NodoLista;
			nuevoNodo->dato = l2->dato;
			nuevoNodo->sig = NULL;
			ptr->sig = nuevoNodo;

			ptr = ptr->sig;
		
			int nro = l2->dato;
			while (l2->sig != NULL && l2->sig->dato == nro) {
				l2 = l2->sig;
			}
		l2 = l2->sig;
	}
	NodoLista* aux = nueva;  //
	nueva = nueva->sig;
	delete aux;
	return nueva;
}

void eliminarDuplicadosListaOrdenadaDos(NodoLista*& l) {
	if (l == NULL || l->sig == NULL) return;

	NodoLista* a = new NodoLista;  
	a->sig = l;
	NodoLista* prev = a;
	NodoLista* ptr = l;

	while (ptr != NULL) {
		bool duplicado = false;
		while (ptr->sig != NULL && ptr->dato == ptr->sig->dato) {
			duplicado = true;
			NodoLista* temp = ptr->sig;
			ptr->sig = temp->sig;
			delete temp;  
		}

		if (duplicado) {
			NodoLista* temp = ptr;
			ptr = ptr->sig;
			delete temp;  
			prev->sig = ptr;
		}
		else {
			prev = ptr;
			ptr = ptr->sig;
		}
	}

	l = a->sig;
	delete a;
}


bool palindromo(NodoLista* l)
{
	// este recursivo queda feo
	// crearlo al reves con insertar ppio
	// y ver si son iguales
	return false;
}


// PRE: recibe dos listas simplemente encadenadas
// POST: elimina los nodos desde el ppio hasta el largo de la lista 'sec' y devuelve el siguiente nodo luego del borrado
NodoLista* borrarSecuencia(NodoLista* l, NodoLista* sec) {
	while (sec) {
		NodoLista* aux = l;
		l = l->sig;
		sec = sec->sig;
		delete aux;
	}
	return l;
}

void eliminarSecuencia(NodoLista*& l, NodoLista* secuencia) {
	if (l == NULL || secuencia == NULL) return;

	NodoLista* ptrL = l;
	NodoLista* ptrS = secuencia;
	while (ptrL != NULL && ptrL->dato == ptrS->dato) { // si la secuencia esta al ppio	
		ptrL = ptrL->sig;
		ptrS = ptrS->sig;

		if (ptrS == NULL) {
			l = borrarSecuencia(l, secuencia);
			return;
		}
	}

	while (ptrL != NULL) { // resto de la lista
		NodoLista* aux = ptrL;
		ptrS = secuencia;
		while (ptrL != NULL && ptrL->sig != NULL && ptrL->sig->dato == ptrS->dato) {

			ptrL = ptrL->sig;
			ptrS = ptrS->sig;

			if (ptrS == NULL) {
				aux->sig = borrarSecuencia(aux->sig, secuencia);
				return;
			}
		}
		ptrL = ptrL->sig;
	}
}

void moverNodo(NodoLista* &lista, unsigned int inicial, unsigned int final)
{
	// IMPLEMENTAR SOLUCION
}
