/** ************************************************************************
 *
 * Fisier header pentru functiile necesare pentru cozile cu prioritati.
 *
 ***************************************************************************/

#pragma once

#include <cstdint>
#include <queue>
#include <vector>
using namespace std;
template <class T>
class PriorityQueue {
   private:
	vector<queue<T>>* coada;
	uint32_t maxPriority;
	uint32_t dimTotal;
   public:
	/**
	 * Constructorul va crea un PriorityQueue.
	 *
	 * @param maxPriorityValue prioritatatea cea mai mica din coada (valoarea maxima).
	 */
	PriorityQueue(uint32_t maxPriorityValue) {
		maxPriority = maxPriorityValue;
		dimTotal = 0;
		coada = new vector<queue<T>>(maxPriority+1);
	}

	/**
	 * Functia va intoarce numarul de elemente din coada.
	 * @return numarul de elemente din coada.
	 */
	uint32_t size() {
		return dimTotal;
	}

	/**
	 * Functia va intoarce true daca coada este goala.
	 * @return true dacă coada este goala, altfel false
	 */
	bool empty() {
		return dimTotal == 0;
	}

	/**
	 * Functia va insera in coada elementul cu prioritatea specificata.
	 * @param value elementul care trebuie adaugat in coada.
	 * @param priority prioritatea cu care se adauga in coada elementul.
	 */
	void push(T value, uint32_t priority) {
		(*coada)[priority].push(value);
		dimTotal++;
	}

	/**
	 * Functia va extrage si elimina din coada pacientul cu prioritatea maxima.
	 * @return elementul cu prioritatea maxima
	 */
	T pop() {
		for(int i=0;i<=maxPriority;i++) {
			if(!(*coada)[i].empty()) {
				T v = (*coada)[i].front();
				(*coada)[i].pop();
				dimTotal--;
				return v;
			}
		}
		return T();
	}

	/**
	 * Destructorul dezaloca memoria utilizata de coada, daca s-a alocat in
	 * constructor. Altfel, lasat-l gol.
	 */
	~PriorityQueue() {
		delete coada;
	}
};