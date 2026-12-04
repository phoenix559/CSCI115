#include "EdgePriorityQueue.h"


EdgeNode::EdgeNode(int u, int v, int w) : u(u), v(v), w(w) {
}

void EdgePriorityQueue::sift_up(int index) {
	int current = index;
	bool still_sifting = true;

	while (current > 0 && still_sifting == true) {
		int parent_index = (current - 1) / 2;
		if (data[current]->w < data[parent_index]->w) {
			EdgeNode* temp = data[current];
			data[current] = data[parent_index];
			data[parent_index] = temp;
			current = parent_index;
		}
		else {
			still_sifting = false;
		}
	}
}


void EdgePriorityQueue::sift_down(int index) {
	int current = index;
	bool still_sifting = true;

	while (still_sifting == true) {
		int left_child = (2 * current) + 1;
		int right_child = (2 * current) + 2;
		int smallest = current;

		if (left_child < size && data[left_child]->w < data[smallest]->w) {
			smallest = left_child;
		}

		if (right_child < size && data[right_child]->w < data[smallest]->w) {
			smallest = right_child;
		}

		if (smallest != current) {
			EdgeNode* temp = data[current];
			data[current] = data[smallest];
			data[smallest] = temp;
			current = smallest;
		}
		else {
			still_sifting = false;
		}
	}
}

EdgePriorityQueue::EdgePriorityQueue(): EdgePriorityQueue(MAX_CAPACITY, nullptr) {}
EdgePriorityQueue::EdgePriorityQueue(int max_capacity, EdgeNode* arg_data):size(0),capacity(max_capacity) {
	
	if (capacity > 0) {
		data = new EdgeNode*[capacity]{};
		if (arg_data) {
			data[0] = arg_data;
			size = 1;
		}
	}
}

EdgePriorityQueue::~EdgePriorityQueue() {
	for (int i = 0; i < size; i++) {
		delete data[i];
	}
	delete[] data;
	data = nullptr;
	size = 0;
	capacity = 0;
}
void EdgePriorityQueue::enqueue(EdgeNode* edge) {
	if (edge && data && size < capacity) {
		data[size] = edge;
		sift_up(size);
		size = size + 1;
	}
    
}
EdgeNode* EdgePriorityQueue::dequeue() {
	if (size == 0) {
		return nullptr;
	}
	EdgeNode* min_node = data[0];
	data[0] = data[size - 1];
	size = size - 1;
	sift_down(0);
	return min_node;
}

bool EdgePriorityQueue::is_empty() {
	return (size==0);
}

int EdgePriorityQueue::get_size() {
		return size;
}