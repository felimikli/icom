#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T>
struct ListNode
{
  T elt;              // Contenido del nodo 
  ListNode<T> *pNext; // Puntero al nodo siguiente
  // Constructor
  ListNode(T val, ListNode<T> *next = nullptr) : elt(val), pNext(next) {}
};

//======================================================
// Clase myPriorityQueue
//======================================================
template <typename T, typename Compare = std::less<T>>
class PriorityQueue
{
private:
  Compare comp;

protected:
  ListNode<T> *pHead; // puntero a la cabeza de la lista

public:
  // constructor por defecto, genera una lista vacia
  PriorityQueue() { pHead = nullptr; }

  // destruye la Queue liberando todos sus nodos
  ~PriorityQueue()
  {
    while(pHead != nullptr) {
      ListNode<T>* temp = pHead;
      pHead = pHead->pNext;
      delete temp;
    }
  }

  // retorna true si esta vacia
  bool is_empty() const
  {
    return pHead == nullptr;
  }

  // Retorna la cantidad de nodos en la cola
  size_t numNodes() const
  {
    size_t count = 0;
    ListNode<T>* current = pHead;
    while(current != nullptr) {
      count++;
      current = current->pNext;
    }
    return count;
  }

  // Inserta un elemento en la cola de prioridad
  void put(T value)
  {
    ListNode<T>* newNode = new ListNode<T>(value);
    if(is_empty() || comp(value, pHead->elt)) {
      newNode->pNext = pHead;
      pHead = newNode;
    } else {
      ListNode<T>* current = pHead;
      while(current->pNext != nullptr && !comp(value, current->pNext->elt)) {
        current = current->pNext;
      }
      newNode->pNext = current->pNext;
      current->pNext = newNode;
    }
  }

  // Retorna el elemento de mayor prioridad sin extraerlo
  T top() const
  {
    if(is_empty()) {
      throw runtime_error("PriorityQueue is empty");
    }
    return pHead->elt;
  }

  // Extrae el elemento de mayor prioridad de la cola y lo retorna
  T get()
  {
    if(is_empty()) {
      throw runtime_error("PriorityQueue is empty");
    }
    ListNode<T>* temp = pHead;
    T value = pHead->elt;
    pHead = pHead->pNext;
    delete temp;
    return value;
  }

  // Imprime el contenido de la cola de prioridad
  void print() const
  {
    ListNode<T>* current = pHead;
    cout << "PriorityQueue: ";
    while(current != nullptr) {
      cout << current->elt << " ";
      current = current->pNext;
    }
    cout << endl;
  }
};

int main()
{
  PriorityQueue<int> pq;

  pq.put(10);
  pq.put(4);
  pq.put(25);
  pq.put(17);
  pq.put(2);
  cout << "La cola de prioridad pq contiene " << pq.numNodes() << " elementos" << endl;
  pq.print();
  cout << "Top: " << pq.top() << endl;
  cout << "Elemento mas prioritario que sale de la cola: " << pq.get() << endl;
  pq.print();

  return 0;
}
