#include <iostream>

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
// Clase PriorityQueue
//======================================================
template <typename T, typename Compare = std::greater<T>>
class PriorityQueue
{
private:
  Compare comp;

protected:
  ListNode<T> *pHead; // puntero a la cabeza de la lista

public:
  // constructor por defecto, genera una lista vacia
  PriorityQueue() {
	  pHead = nullptr;
  }

  // destruye la Queue liberando todos sus nodos
  ~PriorityQueue()
  {
	  while(pHead != nullptr){
		  ListNode<T>* aux = pHead;
		  pHead = pHead->pNext;
		  delete aux;
	  }
  }

  // retorna true si esta vacia
  bool is_empty() const
  {
	  return (pHead == nullptr);
  }

  // Retorna la cantidad de nodos en la cola
  size_t numNodes() const
  {
	  size_t c = 0;
	  ListNode<T>* aux = pHead;

	  while(aux != nullptr){
		  c++;
		  aux = aux->pNext;
	  }

	  return c;
  }

  // Inserta un elemento en la cola de prioridad
  void put(T value)
  {
	  //La idea es la siguiente.
	  //Recorro hasta que encuentre uno con un hijo con prioridad menor a T.
	  //Si lo ecuentro, meto el nodo antes de este hijo.
	  //
	  //Tengo que darle un tratamiento especial si tiene un valor más alto que phead.

	  if(pHead == nullptr){
		  pHead = new ListNode<T>(value);
		  return;
	  }
	  
	  ListNode<T>* aux = pHead;
	 

	  if(comp(value,aux->elt))){
		  pHead = new ListNode<T>(value,aux);
		  return;
	  }

	  ListNode<T>* hijo = aux->pNext;

	  while(hijo != nullptr){
		  if(hijo->elt < value){ //los intercambio
			ListNode<T>* temp = new ListNode<T>(value, hijo);
			aux->pNext = temp;
			return;
		  }
		  aux = hijo; hijo = hijo->pNext;
	  }

	  //Si llegué aca tiene la prioridad más chica
	  ListNode<T>* temp = new ListNode<T>(value);
	  aux->pNext = temp;
	  return;
  

  }

  // Retorna el elemento de mayor prioridad sin extraerlo
  T &top() const
  {
	  //tengo que retornar el value de pHead.
	  return pHead->elt;

  }

  // Extrae el elemento de mayor prioridad de la cola y lo retorna
  T get()
  {
	  T value = pHead->elt;

	  ListNode<T>* temp = pHead;

	  pHead = pHead->pNext;
	  delete temp;

	  return value;
  }

  // Imprime el contenido de la cola de prioridad
  void print() const
  {
	  ListNode<T>* aux = pHead;

	  while(aux != nullptr){
		  cout << aux->elt << endl;
		  aux = aux->pNext;
	  }

	  return;

  }
};

template<class QUEUE>
void testQueue(QUEUE &pq)
{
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

}

int main()
{
    cout << "*** Prueba para cola con prioridad de mayor a menor\n";
    PriorityQueue<int> pq;
    testQueue(pq);
    
    cout << "*** Prueba para cola con prioridad de menor a mayor\n";
    PriorityQueue<int, less<int>> pq2;
    testQueue(pq2);

    return 0;
}
