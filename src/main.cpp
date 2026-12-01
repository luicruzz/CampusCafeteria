#include <iostream>
#include "LinkedList.h"
#include "Queue.h"
#include "Stack.h"

using namespace std;

int main() {
    LinkedList<int> lista;
    Queue<int> cola;
    Stack<int> pila;
    int dato = 0;

    // add two numbers and remove the first one
    lista.pushBack(10);
    lista.pushBack(20);
    lista.removeValue(10);
    cout << "Lista: " << *lista.getAt(0) << endl;

    // the queue returns the first value added
    cola.enqueue(10);
    cola.enqueue(20);
    cout << "Cola: ";
    while (cola.dequeue(dato)) {
        cout << dato << " ";
    }
    cout << endl;

// the stack returns the last value added    
    pila.push(10);
    pila.push(20);
    cout << "Pila: ";
    while (pila.pop(dato)) {
        cout << dato << " ";
    }
    cout << endl;

    return 0;
}