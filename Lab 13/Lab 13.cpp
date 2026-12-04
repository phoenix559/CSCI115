#include <iostream>
#include <utility>
#include <climits>

class Node
{
public:
    Node(int id = 0, int w = 1, Node* next = nullptr, Node* prev = nullptr);
    ~Node();
    void set_vertex_id(int id);
    void set_weight(int w);
    void set_next(Node* next_node);
    void set_prev(Node* prev_node);
    void set_head(Node* temp);
    Node* get_next();
    Node* get_prev();
    int get_vertex_id();
    int get_weight();
private:
    int vertex_id;
    int weight;
    Node* prev;
    Node* next;
    Node* head_node;
};


class List
{
public:
    List();
    ~List();

    void insert(int v, int w = 1);
    bool remove(int v);
    bool contains(int v);
    void report();

    Node* get_head();
    Node* get_tail();
    int get_size();
    int get_weight(int v);

private:
    Node* head_node;
    Node* tail_node;
    int size;
};

// ================= Node Implementation =================

Node::Node(int id, int w, Node* next_node, Node* prev_node)
{
	set_vertex_id(id);
	set_weight(w);
	set_next(next_node);
	set_prev(prev_node);
	head_node = nullptr;
}

Node::~Node()
{
}

void Node::set_vertex_id(int id) { vertex_id = id; }
void Node::set_weight(int w) { weight = w; }
void Node::set_next(Node* next_node) { next = next_node; }
void Node::set_prev(Node* prev_node) { prev = prev_node; }
Node* Node::get_next() { return next; }
Node* Node::get_prev() { return prev; }
int Node::get_vertex_id() { return vertex_id; }
int Node::get_weight() {return weight; }
void Node::set_head(Node* temp) { head_node = temp; }

// ================= List Implementation =================
List::List()
{
	head_node = nullptr;
	tail_node = nullptr;
	size = 0;
}

List::~List()
{
	Node* curr = head_node;
	while (curr != nullptr)
	{
		Node* next_temp = curr->get_next();
		delete curr;
		curr = next_temp;
	}
	head_node = nullptr;
	tail_node = nullptr;
	size = 0;
}

void List::insert(int v,int w)
{
	Node* new_node = new Node(v, w, nullptr, tail_node);
	if (head_node == nullptr)
	{
		head_node = new_node;
		tail_node = new_node;
	}
	else
	{
		tail_node->set_next(new_node);
		tail_node = new_node;
	}
	size = size + 1;
}

bool List::contains(int v)
{
	return (get_weight(v) != -1);
}

bool List::remove(int v)
{
	bool removed = false;
	Node* curr = head_node;
	while (curr != nullptr && removed == false)
	{
		if (curr->get_vertex_id() == v)
		{
			if (curr == head_node && curr == tail_node)
			{
				head_node = nullptr;
				tail_node = nullptr;
			}
			else if (curr == head_node)
			{
				head_node = curr->get_next();
				head_node->set_prev(nullptr);
			}
			else if (curr == tail_node)
			{
				tail_node = curr->get_prev();
				tail_node->set_next(nullptr);
			}
			else
			{
				Node* p = curr->get_prev();
				Node* n = curr->get_next();
				p->set_next(n);
				n->set_prev(p);
			}

			delete curr;
			size = size - 1;
			removed = true;
		}
		else
		{
			curr = curr->get_next();
		}
	}
	return removed;
}

void List::report()
{
	Node* curr = head_node;
	while (curr != nullptr)
	{
		std::cout << curr->get_vertex_id() << "(w: " << curr->get_weight() << ")";
		if (curr->get_next() != nullptr)
		{
			std::cout << " -> ";
		}
		curr = curr->get_next();
	}
}

Node* List::get_head() { return head_node; }
Node* List::get_tail() { return tail_node; }
int List::get_size() { return size; }

int List::get_weight(int v)
{
	int result_weight = -1;
	bool found = false;
	Node* curr = head_node;

	while (curr != nullptr && found == false)
	{
		if (curr->get_vertex_id() == v)
		{
			result_weight = curr->get_weight();
			found = true;
		}
		else
		{
			curr = curr->get_next();
		}
	}

	return result_weight;
}


// EdgePriority Queue
#define MAX_CAPACITY 512

struct EdgeNode {
	int u = -1;
	int v = -1;
	int w = INT_MAX;
	EdgeNode(int u = -1, int v = -1, int w = INT_MAX);
};


class EdgePriorityQueue {
private:
	EdgeNode ** data = nullptr;
	int size = 0;
	int capacity = MAX_CAPACITY;
	void sift_up(int index);
	void sift_down(int index);
public:
	EdgePriorityQueue();
	EdgePriorityQueue(int max_capacity, EdgeNode *arg_data = nullptr);
	~EdgePriorityQueue();
	void enqueue(EdgeNode * edge);
	EdgeNode * dequeue();
	bool is_empty();
	int get_size();
};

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


//Priority Queue


struct PQNode {
	int vertex_id = 0;
	int distance = 0;
	PQNode(int vertex_id = 0, int distance = 0);
};

class PriorityQueue {
private:
	PQNode ** data = nullptr;
	int size = 0;
	int capacity = MAX_CAPACITY;
	void sift_up(int index);
	void sift_down(int index);
public:
	PriorityQueue() = default;
	PriorityQueue(int max_capacity, PQNode *arg_data = nullptr);
	~PriorityQueue();
	void enqueue(PQNode* v);
	PQNode* dequeue();
	void decrease_key(int target_vertex_id, int new_cost);;
	bool is_empty();
	int get_size();
};

PQNode::PQNode(int vertex_id, int distance) {
	this->vertex_id = vertex_id;
	this->distance = distance;
}

void PriorityQueue::sift_up(int index) {
	int current = index;
	bool still_sifting = true;

	while (current > 0 && still_sifting == true) {
		int parent_index = (current - 1) / 2;
		if (data[current]->distance < data[parent_index]->distance) {
			PQNode* temp = data[current];
			data[current] = data[parent_index];
			data[parent_index] = temp;
			current = parent_index;
		}
		else {
			still_sifting = false;
		}
	}
}

void PriorityQueue::sift_down(int index) {
	int current = index;
	bool still_sifting = true;

	while (still_sifting == true) {
		int left_child = (2 * current) + 1;
		int right_child = (2 * current) + 2;
		int smallest = current;

		if (left_child < size && data[left_child]->distance < data[smallest]->distance) {
			smallest = left_child;
		}

		if (right_child < size && data[right_child]->distance < data[smallest]->distance) {
			smallest = right_child;
		}

		if (smallest != current) {
			PQNode* temp = data[current];
			data[current] = data[smallest];
			data[smallest] = temp;
			current = smallest;
		}
		else {
			still_sifting = false;
		}
	}
}


PriorityQueue::PriorityQueue(int max_capacity, PQNode* arg_data):capacity(max_capacity) {
	data = new PQNode*[capacity];
	data[0] = arg_data;

}

PriorityQueue::~PriorityQueue() {
	delete[] data;
}
void PriorityQueue::enqueue(PQNode* v) {
	if (size < capacity) {
		data[size] = v;
		sift_up(size);
		size = size + 1;
	}
    
}
PQNode* PriorityQueue::dequeue() {
	if (size == 0) {
		return nullptr;
	}
	PQNode* min_node = data[0];
	data[0] = data[size - 1];
	size = size - 1;
	sift_down(0);
	return min_node;
}

void PriorityQueue::decrease_key(int target_vertex_id, int new_cost)
{
	if (data == nullptr || size <= 0)
	{
		return;
	}

	int found_index = -1;
	int i = 0;
	while (i < size && found_index == -1)
	{
		if (data[i] != nullptr && data[i]->vertex_id == target_vertex_id)
		{
			found_index = i;
		}
		else
		{
			i = i + 1;
		}
	}

	if (found_index != -1)
	{
		data[found_index]->distance = new_cost;
		sift_up(found_index);
	}
}

bool PriorityQueue::is_empty() {
	return (size==0);
}

int PriorityQueue::get_size() {
		return size;
}


//Graph


class Graph
{
private:
	int num_vertices;
	List** Pointing; // Dynamic array of List pointers (adjacency list)3
	void print_dijkstra_results(int source_vertex, int* distance, int* predecessor);
	int find_set(int *set_array, int u);
	void union_set(int *set_array, int u, int v);
	EdgePriorityQueue *populate_edge_priority_queue();
	int *generate_set_array();
	void print_kruskal(EdgeNode* mst, int mst_count);

public:
	Graph(int num_vertices = 0);
	~Graph();

	bool check_exist(int u, int v);
	void Add(int u, int v, int w = 1);
	void Remove(int u, int v);
	int retrieve_edge(int u, int v);
	List* adjacent_vertices(int u) const;
	void Print();
	//void BFS(int start_vertex);

	int get_num_vertices() const;
    
	int* Dijkstra(int source_vertex);
	std::pair<bool,int*> Dijkstra(int source_vertex, int destination_vertex);
	void Dijkstra(int source_vertex, int* destinations, int num_destinations);
 
	void Kruskal();


};

Graph::Graph(int num_vertices)
{
	this->num_vertices = num_vertices;
	Pointing = new List*[num_vertices];
	for (int i = 0; i < num_vertices; i++)
	{
		Pointing[i] = new List();
	}
}

Graph::~Graph()
{
	for (int i = 0; i < num_vertices; i++)
	{
		delete Pointing[i];
	}
	delete[] Pointing;
	Pointing = nullptr;
}

bool Graph::check_exist(int u, int v)
{
	if (u < 0 || u >= num_vertices || v < 0 || v >= num_vertices)
	{
		return false;
	}
	return Pointing[u]->contains(v);
}

void Graph::Add(int u, int v, int w)
{
	if (u >= 0 && u < num_vertices && v >= 0 && v < num_vertices)
	{
		bool already_exists = check_exist(u, v);
		if (already_exists == false)
		{
			Pointing[u]->insert(v,w);
		}
	}
}

void Graph::Remove(int u, int v)
{
	if (u >= 0 && u < num_vertices && v >= 0 && v < num_vertices)
	{
		Pointing[u]->remove(v);
	}
}

int Graph::retrieve_edge(int u, int v)
{
	if (u >= 0 && u < num_vertices && v >= 0 && v < num_vertices) {
		return Pointing[u]->get_weight(v);
	}
	return -1;
}

List* Graph::adjacent_vertices(int u) const
{
	if (u >= 0 && u < num_vertices)
	{
		return Pointing[u];
	}
	return nullptr;
}

void Graph::Print()
{
	std::cout << "--- Adjacency List ---" << std::endl;
	for (int i = 0; i < num_vertices; i = i + 1)
	{
		std::cout << "Vertex " << i << ": [ ";
		Pointing[i]->report();
		std::cout << " ]" << std::endl;
	}
}
/*
void Graph::BFS(int start_vertex)
{
	if (start_vertex < 0 || start_vertex >= num_vertices)
	{
		std::cout << "Invalid starting vertex!" << std::endl;
		return;
	}

	bool* visited = new bool[num_vertices];
	for (int i = 0; i < num_vertices; i = i + 1)
	{
		visited[i] = false;
	}

	Queue q;

	visited[start_vertex] = true;
	q.enqueue(start_vertex);

	std::cout << "BFS Traversal starting from vertex " << start_vertex << ": ";

	while (q.is_empty() == false)
	{
		int curr = q.dequeue();
		std::cout << curr << " ";

		List* neighbors = Pointing[curr];
		Node* curr_neighbor = neighbors->get_head();

		while (curr_neighbor != nullptr)
		{
			int neighbor_val = curr_neighbor->get_vertex_id();
			if (visited[neighbor_val] == false)
			{
				visited[neighbor_val] = true;
				q.enqueue(neighbor_val);
			}
			curr_neighbor = curr_neighbor->get_next();
		}
	}

	std::cout << std::endl;

	delete[] visited;
}
*/
int Graph::get_num_vertices() const {return num_vertices;}

int* Graph::Dijkstra(int source_vertex)
{
	if (source_vertex < 0 || source_vertex >= num_vertices)
	{
		std::cout << "Invalid source vertex!" << std::endl;
		return nullptr;
	}

	int* distance = new int[num_vertices];
	int* predecessor = new int[num_vertices];
	bool* visited = new bool[num_vertices];
	bool* in_queue = new bool[num_vertices];
	bool path_found = true;

	PriorityQueue pq(num_vertices);

	for (int i = 0; i < num_vertices; i = i + 1)
	{
		distance[i] = INT_MAX;
		predecessor[i] = -1;
		visited[i] = false;
		in_queue[i] = false;
	}

	distance[source_vertex] = 0;

	PQNode* start_node = new PQNode();
	start_node->vertex_id = source_vertex;
	start_node->distance = 0;
	pq.enqueue(start_node);
	in_queue[source_vertex] = true;

	while (pq.is_empty() == false)
	{
		PQNode* curr_pq = pq.dequeue();
		int u = curr_pq->vertex_id;
		delete curr_pq;
		in_queue[u] = false;

		if (visited[u] == false)
		{
			visited[u] = true;

			List* neighbors = adjacent_vertices(u);
			Node* curr_edge = neighbors->get_head();

			while (curr_edge != nullptr)
			{
				int v = curr_edge->get_vertex_id();
				int weight = curr_edge->get_weight();

				if (visited[v] == false && distance[u] != INT_MAX && weight != INT_MAX && weight > 0)
				{
					int new_cost = distance[u] + weight;
					if (new_cost < distance[v])
					{
						distance[v] = new_cost;
						predecessor[v] = u;

						if (in_queue[v] == true)
						{
							pq.decrease_key(v, new_cost);
						}
						else
						{
							PQNode* next_node = new PQNode();
							next_node->vertex_id = v;
							next_node->distance = new_cost;
							pq.enqueue(next_node);
							in_queue[v] = true;
						}
					}
				}
				curr_edge = curr_edge->get_next();
			}
		}
	}

	//print_dijkstra_results(source_vertex, distance, predecessor);

	delete[] distance;
	//delete[] predecessor;
	delete[] visited;
	delete[] in_queue;
	return predecessor;
}

std::pair<bool,int*> Graph::Dijkstra(int source_vertex, int destination_vertex)
{
	if (source_vertex < 0 || source_vertex >= num_vertices ||
	    destination_vertex < 0 || destination_vertex >= num_vertices)
	{
		std::cout << "Invalid source or destination vertex!" << std::endl;
		return {false,nullptr};
	}

	int* distance = new int[num_vertices];
	int* predecessor = new int[num_vertices];
	bool* visited = new bool[num_vertices];
	bool* in_queue = new bool[num_vertices];
	PriorityQueue pq(num_vertices);

	for (int i = 0; i < num_vertices; i = i + 1)
	{
		distance[i] = INT_MAX;
		predecessor[i] = -1;
		visited[i] = false;
		in_queue[i] = false;
	}

	distance[source_vertex] = 0;

	PQNode* start_node = new PQNode();
	start_node->vertex_id = source_vertex;
	start_node->distance = 0;
	pq.enqueue(start_node);
	in_queue[source_vertex] = true;

	bool reached_destination = false;

	while (pq.is_empty() == false && reached_destination == false)
	{
		PQNode* curr_pq = pq.dequeue();
		int u = curr_pq->vertex_id;
		delete curr_pq;
		in_queue[u] = false;

		if (u == destination_vertex)
		{
			visited[u] = true;
			reached_destination = true;
		}
		else if (visited[u] == false)
		{
			visited[u] = true;

			List* neighbors = adjacent_vertices(u);
			Node* curr_edge = neighbors->get_head();

			while (curr_edge != nullptr)
			{
				int v = curr_edge->get_vertex_id();
				int weight = curr_edge->get_weight();

				if (visited[v] == false && distance[u] != INT_MAX && weight != INT_MAX && weight > 0)
				{
					int new_cost = distance[u] + weight;
					if (new_cost < distance[v])
					{
						distance[v] = new_cost;
						predecessor[v] = u;

						if (in_queue[v] == true)
						{
							pq.decrease_key(v, new_cost);
						}
						else
						{
							PQNode* next_node = new PQNode();
							next_node->vertex_id = v;
							next_node->distance = new_cost;
							pq.enqueue(next_node);
							in_queue[v] = true;
						}
					}
				}
				curr_edge = curr_edge->get_next();
			}
		}
	}

	//std::cout << "\n[Version 2: Source " << source_vertex << " -> Destination " << destination_vertex << "]";
	//print_dijkstra_results(source_vertex, distance, predecessor);

	delete[] distance;
	//delete[] predecessor;
	delete[] visited;
	delete[] in_queue;
	return {reached_destination, predecessor};
}

void Graph::Dijkstra(int source_vertex, int* destinations, int num_destinations)
{
	if (source_vertex < 0 || source_vertex >= num_vertices || destinations == nullptr || num_destinations <= 0)
	{
		std::cout << "Invalid source or destination list!" << std::endl;
		return;
	}

	int* distance = new int[num_vertices];
	int* predecessor = new int[num_vertices];
	bool* visited = new bool[num_vertices];
	bool* in_queue = new bool[num_vertices];
	bool* is_target = new bool[num_vertices];
	bool path_found = true;

	PriorityQueue pq(num_vertices);

	for (int i = 0; i < num_vertices; i ++)
	{
		distance[i] = INT_MAX;
		predecessor[i] = -1;
		visited[i] = false;
		in_queue[i] = false;
		is_target[i] = false;
	}

	int remaining_targets = 0;
	for (int i = 0; i < num_destinations; i++)
	{
		int d = destinations[i];
		if (d >= 0 && d < num_vertices && is_target[d] == false)
		{
			is_target[d] = true;
			remaining_targets++;
		}
	}

	distance[source_vertex] = 0;

	PQNode* start_node = new PQNode();
	start_node->vertex_id = source_vertex;
	start_node->distance = 0;
	pq.enqueue(start_node);
	in_queue[source_vertex] = true;

	while (pq.is_empty() == false && remaining_targets > 0)
	{
		PQNode* curr_pq = pq.dequeue();
		int u = curr_pq->vertex_id;
		delete curr_pq;
		in_queue[u] = false;

		if (visited[u] == false)
		{
			visited[u] = true;

			if (is_target[u] == true)
			{
				remaining_targets --;
			}

			if (remaining_targets > 0)
			{
				List* neighbors = adjacent_vertices(u);
				Node* curr_edge = neighbors->get_head();

				while (curr_edge != nullptr)
				{
					int v = curr_edge->get_vertex_id();
					int weight = curr_edge->get_weight();

					if (visited[v] == false && distance[u] != INT_MAX && weight != INT_MAX && weight > 0)
					{
						int new_cost = distance[u] + weight;
						if (new_cost < distance[v])
						{
							distance[v] = new_cost;
							predecessor[v] = u;

							if (in_queue[v] == true)
							{
								pq.decrease_key(v, new_cost);
							}
							else
							{
								PQNode* next_node = new PQNode();
								next_node->vertex_id = v;
								next_node->distance = new_cost;
								pq.enqueue(next_node);
								in_queue[v] = true;
							}
						}
					}
					curr_edge = curr_edge->get_next();
				}
			}
		}
	}

	std::cout << "\n[Version 3: Source " << source_vertex << " -> Multiple Destinations]";
	print_dijkstra_results(source_vertex, distance, predecessor);

	delete[] distance;
	delete[] predecessor;
	delete[] visited;
	delete[] in_queue;
	delete[] is_target;
	
}

void Graph::print_dijkstra_results(int source_vertex, int* distance, int* predecessor)
{
	std::cout << "\nDijkstra Results (Source = " << source_vertex << "):" << std::endl;

	std::cout << "Vertex:      ";
	for (int i = 0; i < num_vertices; i = i + 1)
	{
		std::cout << i << "\t";
	}
	std::cout << std::endl;

	std::cout << "Distance:    ";
	for (int i = 0; i < num_vertices; i = i + 1)
	{
		if (distance[i] == INT_MAX)
		{
			std::cout << "INF\t";
		}
		else
		{
			std::cout << distance[i] << "\t";
		}
	}
	std::cout << std::endl;

	std::cout << "Predecessor: ";
	for (int i = 0; i < num_vertices; i = i + 1)
	{
		std::cout << predecessor[i] << "\t";
	}
	std::cout << std::endl;
}

int Graph::find_set(int* set_array, int u) {
    return (set_array[u] < 0) ?  u:  (set_array[u]=find_set(set_array, set_array[u]));
    
}

void Graph::union_set(int * set_array, int u, int v) {
    if (u < 0 || u >= num_vertices || v < 0 || v >= num_vertices || u == v) {return;}
    if (set_array[u] <= set_array[v]) {
        set_array[u] = set_array[u] + set_array[v];
        set_array[v] = u;
    }
    else {
        set_array[v] = set_array[v] + set_array[u];
        set_array[u] = v;
    }
}

EdgePriorityQueue* Graph::populate_edge_priority_queue() {
    EdgePriorityQueue* ePQ = new EdgePriorityQueue((num_vertices * (num_vertices - 1)) / 2);
    for (int u = 0; u < (num_vertices); u++) {
        List* current_u_list = Pointing[u];
        Node* current_v_node = current_u_list->get_head();
        while (current_v_node) {
            int v = current_v_node->get_vertex_id();
            if (u < v){
                int w = current_v_node->get_weight();
                EdgeNode * edge = new EdgeNode(u, v, w);
                ePQ->enqueue(edge);
            }
            current_v_node = current_v_node->get_next();
        }
    }
    return ePQ;
}
int* Graph::generate_set_array() {
    int * disjoint_set = new int[num_vertices];
    for (int i = 0; i < num_vertices; i++) {
        disjoint_set[i] = -1;
    }
    return disjoint_set;
}
void Graph::print_kruskal(EdgeNode* mst, int mst_count) {
    for (int i = 0; i < mst_count; i++) {
        std::cout << mst[i].u << "---" << mst[i].w << "---" << mst[i].v << std::endl;
    }
}

void Graph::Kruskal() {
    if (num_vertices <= 0) { return; } // guard vs empty g
    int * disjoint_set = generate_set_array();
    EdgeNode* mst = new EdgeNode[num_vertices - 1]{};
    EdgePriorityQueue* ePQ = populate_edge_priority_queue();
    int mst_count = 0;
    int u = 0, v = 0, u_set = 0, v_set = 0;
    EdgeNode* current_edge = nullptr;

    while (!ePQ->is_empty() && mst_count < num_vertices - 1) {
        current_edge = ePQ->dequeue();
        u = current_edge->u;
        v = current_edge->v;
        u_set = find_set(disjoint_set, u);
        v_set = find_set(disjoint_set, v);
        if (v_set != u_set) {
            mst[mst_count] = *current_edge;
            mst_count++;
            union_set(disjoint_set, u_set, v_set);
        }
        delete current_edge;
    }

    print_kruskal(mst, mst_count);
    delete[] mst;
    delete ePQ;
    delete [] disjoint_set;
}


int main () {
    Graph g = Graph(8);
    g.Add(1,2,5);
    g.Add(1,4,17);
    g.Add(2,3,13);
    g.Add(2,4,12);
    g.Add(2,7,8);
    g.Add(3,5,6);
    g.Add(3,7,11);
    g.Add(4,6,10);
    g.Add(4,7,8);
    g.Add(5,7,14);
    g.Add(6,7,4);
    g.Kruskal();
    return 0;
}//
// Created by phoenix559 on 12/3/26.
//
