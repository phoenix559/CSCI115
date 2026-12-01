#include "AnimalCrossing.h"
#include <iostream>
#include <string>
void AnimalCrossing::generate_load_window(){
	load_window = newwin(LOAD_ROWS, LOAD_COLS, LOAD_START_R, LOAD_START_C);

}

void AnimalCrossing::set_filename(){
	std::string user_input = "";
	bool is_valid = true;
	int row_offset = 1;
	int col_offset = 1;
	std::string header = " Load New Game ";
	int header_r = 0;
	int header_c = (LOAD_COLS - header.length())/2;
	// Populate Selection Screen 
	do {
		is_valid = true;
		clear_window(load_window);
		print_text(load_window, header_r, header_c, header);
		print_text(load_window, row_offset, col_offset, "Choose a map to load:");
		print_text(load_window, row_offset + 1, col_offset, "1. Map 1: Lagoon");
		print_text(load_window, row_offset + 2, col_offset, "2. Map 2: River");
		print_text(load_window, row_offset + 3, col_offset, "3. Map 3: Basin");
		print_text(load_window, row_offset + 4, col_offset, "Enter 1-3: ");
		user_input = read_line(load_window, row_offset + 4, col_offset + 12);
		
		// Validate user input
		if (user_input != "1" && user_input != "2" && user_input != "3"){
			row_offset = 1;
			print_error(load_window, row_offset, col_offset, "Invalid choice! Please try again.");
			row_offset = row_offset + 2;
			is_valid = false;
		}
	}while (!is_valid);
	
	if (user_input == "1"){
		map_filename = "map1.txt";
		print_text(load_window, row_offset, col_offset, "Loading Map 1: Bay");
	}
	else if(user_input == "2"){
		map_filename = "map2.txt";
		print_text(load_window, row_offset, col_offset, "Loading Map 2: Basin");
	}
	else if(user_input == "3"){
		map_filename = "map3.txt";
		print_text(load_window, row_offset, col_offset, "Loading Map 3: Lagoon");	
	}

}

void AnimalCrossing::generate_game_windows(){
	// clear window in preparation for the split game windows.
	destroy_window(load_window);
	
	std::string map_header = "";
	int header_r = 0;
	
	if (map_filename == "map1.txt"){
		map_header = " Bay ";
	}
	else if (map_filename == "map2.txt"){
		map_header = " Basin ";
	}
	else if (map_filename == "map3.txt"){
		map_header = " Lagoon ";
	}
	int outer_c = (OUTER_MAP_COLS - map_header.length()) / 2;
	
	// genereate map 
	map_outer = newwin(OUTER_MAP_ROWS,OUTER_MAP_COLS,OUTER_MAP_START_R,OUTER_MAP_START_C);
	map_inner = newwin(INNER_MAP_ROWS,INNER_MAP_COLS,INNER_MAP_START_R,INNER_MAP_START_C);
	draw_map_headers(map_outer, map_inner, map->get_row(), map->get_col());
	print_text(map_outer, header_r, outer_c, map_header);
	wrefresh(map_outer);
	
	
	// generate map_info
	map_info = newwin(INFO_WIN_ROWS,INFO_WIN_COLS,INFO_WIN_START_R,INFO_WIN_START_C);
	reset_info_window();
}

void AnimalCrossing::generate_map() {
    std::string current_filename = map_filename;
	int row_offset = 1;
	int col_offset = 1;
	std::string header = " Load New Game ";
	int header_r = 0;
	int header_c = (LOAD_COLS - header.length())/2;
    map = new Map();
    bool loaded = false;
    while (!loaded) {
        loaded = map->load_map(current_filename);
        if (!loaded) {
			int error = map->get_error();
			std::string error_msg;
			clear_window(load_window);
			print_text(load_window, header_r, header_c, header);
            print_error(load_window, row_offset, col_offset, "ERROR: Could not load map file " + current_filename + "!");
            if (error == 1) {
                error_msg = "Could not open file.";
            }
            else if (error == 2) {
                error_msg = "Empty line or empty file.";
            }
            else if (error == 3) {
                error_msg = "Column length mismatch.";
            }
            else if (error == 4) {
                error_msg = "Invalid terrain character.";
            }
            else if (error == 5) {
                error_msg = "Row count mismatch.";
            }
            else {
                error_msg = "Unknown map format error.";
            }

            print_error(load_window, row_offset + 1, col_offset, "Error Code " + std::to_string(error) + ": " + error_msg);            
            print_error(load_window, row_offset + 2, col_offset, "Press any key to try again...");
            wgetch(load_window);
            set_filename();
            current_filename = map_filename;
        }
    }
}

void AnimalCrossing::generate_graph() {
    int rows = map->get_row();
    int cols = map->get_col();
    int num_vertices = rows * cols;
    g = new Graph(num_vertices);
    int u_row = 0, u_col = 0, v = 0;
    for (int u = 0; u < num_vertices; u++) {
        u_row = u/cols;
        u_col = u%cols;
        // add North
        if (u_row >0) {
            v = u - cols;
            g->Add(u,v);
        }
        // add East
        if (u_col < cols-1) {
            v = u + 1;
            g->Add(u,v);
        }        
        // add South
        if (u_row<rows-1) {
            v = u + cols;
            g->Add(u,v);
        }
        // add West
        if (u_col > 0) {
            v = u - 1;
            g->Add(u,v);
        }
    }
    
}

int AnimalCrossing::random_number(int min, int max) const {
    return (rand() % (max - min + 1)) + min;
}

bool AnimalCrossing::is_valid_spawn(Animal* current_animal, std::pair<int, int> current_animal_position, const std::pair<int, int>* positions, int placed_count) const {
    int r = current_animal_position.first;
    int c = current_animal_position.second;
    char tile_terrain = 0;
    int size = 0;
    char* impassable_terrain = nullptr;
    int j = 0;
    bool is_passable = true;
    bool is_unique = true;

    if (r < 0 || r >= map->get_row() || c < 0 || c >= map->get_col()) {
        return false;
    }

    tile_terrain = map->get_tile_terrain(r, c);
    size = current_animal->get_impassable_terrain_length();
    impassable_terrain = current_animal->get_impassable_terrain();

    do {
        is_passable = (impassable_terrain[j] != tile_terrain);
        j++;
    } while (is_passable && (j < size));

    j = 0;
    while (is_unique && (j < placed_count)) {
        is_unique = (current_animal_position != positions[j]);
        j++;
    }

    return is_passable && is_unique;
}
bool AnimalCrossing::parse_coordinates(const std::string& input, int& r, int& c) const {
    int open_paren = input.find('(');
    int comma = input.find(',');
    int close_paren = input.find(')');
    std::string r_str = "";
    std::string c_str = "";

    if (open_paren == std::string::npos || comma == std::string::npos || close_paren == std::string::npos) {
        return false;
    }
    if (!(open_paren < comma && comma < close_paren)) {
        return false;
    }

    r_str = input.substr(open_paren + 1, comma - (open_paren + 1));
    c_str = input.substr(comma + 1, close_paren - (comma + 1));

    try {
        r = std::stoi(r_str);
        c = std::stoi(c_str);
    }
    catch (...) {
        return false;
    }

    return true;
}
void AnimalCrossing::reset_info_window(){
	std::string info_header = " Game Info ";
	int header_r = 0;
	int info_c = (INFO_WIN_COLS - info_header.length()) / 2;
	clear_window(map_info);
	box(map_info, 0, 0);
	print_text(map_info, header_r, info_c, info_header);
	
}

void AnimalCrossing::spawn_animals() {
    double spawn_rate = 1.0/50;
    int max_spawn = g->get_num_vertices() * spawn_rate;
    std::string spawn_choice = "";
    bool valid_choice = false;
    int r = 0, c = 0, min_c = 0, max_c = map->get_col() - 1, min_r = 0, max_r = map->get_row() - 1;
    Animal* current_animal = nullptr;
    std::pair<int, int>* positions = nullptr;
    std::pair<int, int> current_animal_position = {-1, -1};
    int animal_type = 0;
    bool is_valid = false;
    std::string coord_input = "";
    bool parsed = false;
	int info_r = 2, info_c = 2;

    if (max_spawn < 1) {
        max_spawn = 1;
    }

    do {

		print_text(map_info, info_r, info_c, "Choose animal spawn mode:");
		info_r++;
		info_r++;
		print_text(map_info, info_r, info_c, "1: 4 animals (1 of each)");
		info_r++;
		print_text(map_info, info_r, info_c + 3, "on random locations");
		info_r++;
		info_r++;
		print_text(map_info, info_r, info_c, "2: 4 animals (1 of each)");
		info_r++;
		print_text(map_info, info_r, info_c + 3, "on chosen locations");
		info_r++;
		info_r++;
		print_text(map_info, info_r, info_c, "3: Up to " + std::to_string(max_spawn) + " random animals");
		info_r++;
		print_text(map_info, info_r, info_c + 3, "on random locations");
		info_r++;
		info_r++;
		print_text(map_info, info_r, info_c, "Enter choice (1-3):");
		spawn_choice = read_line(map_info, info_r, info_c + 20);

        valid_choice = (spawn_choice == "1" || spawn_choice == "2" || spawn_choice == "3");
        if (!valid_choice) {
			reset_info_window();
			info_r = 2;
			print_error(map_info, info_r, info_c, "Invalid choice! Please try again.");
			info_r++;
			print_error(map_info, info_r, info_c, "Press any key to try again.");
			wgetch(map_info);	
            info_r++;            
			info_r++;


        }
    } while (!valid_choice);
	reset_info_window();
	info_r = 2;

    if (spawn_choice == "1" || spawn_choice == "2") {
        animal_count = 4;
        animals = new Animal*[animal_count] {new Monkey(), new Bird(), new Frog(), new Fish()};
        positions = new std::pair<int, int>[animal_count] {{-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}};
        current_animal_position = {-1, -1};

        if (spawn_choice == "1") {
			print_text(map_info, info_r, info_c, "Mode 1 Selected:");
			print_text(map_info, info_r + 1, info_c, "4 animals spawned at");
			print_text(map_info, info_r + 2, info_c + 3, "random locations.");
	 
            for (int i = 0; i < animal_count; i++) {
                current_animal = animals[i];
                do {
                    r = random_number(min_r, max_r);
                    c = random_number(min_c, max_c);
                    current_animal_position = {r, c};
                    is_valid = is_valid_spawn(current_animal, current_animal_position, positions, i);
                } while (!is_valid);

                positions[i] = current_animal_position;
                current_animal->update_location(r, c);
            }
        }
        else {

            for (int i = 0; i < animal_count; i++) {
                map->display(map_inner, animals, i);
                current_animal = animals[i];
                do {
					print_text(map_info, info_r, info_c, "Mode 2 Selected:");
					print_text(map_info, info_r + 1, info_c, "Place 4 animals on chosen");
					print_text(map_info, info_r + 2, info_c + 3, "locations.");
					
					print_text(map_info, info_r + 4, info_c, "Place " + current_animal->get_name());	 
                    print_text(map_info, info_r + 5, info_c, "r: 0-" + std::to_string(map->get_row() - 1) + ", c: 0-" + std::to_string(map->get_col() - 1));
					print_text(map_info, info_r + 6, info_c, "Enter (r,c):");
					coord_input = read_line(map_info, info_r + 6, info_c + 13);
                    parsed = parse_coordinates(coord_input, r, c);
                    if (!parsed) {
                        is_valid = false;
						reset_info_window();
						info_r  =  2;	
                        print_error(map_info, info_r, info_c, "Invalid format!");
                        print_error(map_info, info_r + 1, info_c, "Enter coordinates as (r,c).");
                        print_error(map_info, info_r + 2, info_c, "Press any key to try again.");
                        info_r = info_r + 4;
                        wgetch(map_info);
                    }
                    else {
                        current_animal_position = {r, c};
                        is_valid = is_valid_spawn(current_animal, current_animal_position, positions, i);
                        if (!is_valid) {
							reset_info_window();
							info_r = 2;
							print_error(map_info, info_r, info_c, "Invalid or occupied tile for");
							print_error(map_info, info_r + 1, info_c, current_animal->get_name() + "! Try again.");
							print_error(map_info, info_r + 2, info_c, "Press any key to try again.");
							info_r = info_r + 4;
							wgetch(map_info);
                        }
                    }
                } while (!is_valid);

                positions[i] = current_animal_position;
                current_animal->update_location(r, c);
            }
            
        }
        delete [] positions;
    }
    else if (spawn_choice == "3") {
		print_text(map_info, info_r, info_c, "Mode 3 Selected:");
		print_text(map_info, info_r + 1, info_c, "Spawning " + std::to_string(max_spawn) + " random ");
		print_text(map_info, info_r + 2, info_c + 3, "locations and animals.");
        info_r = info_r + 4;
        do {
            print_text(map_info, info_r, info_c, "Enter number of animals");
            print_text(map_info, info_r + 1, info_c + 3, "(between 1 and " + std::to_string(max_spawn));
            print_text(map_info, info_r + 2, info_c, "Count:");
            std::string number_of_animals = read_line(map_info, info_r + 2, info_c + 7);

            try {
                animal_count = stoi(number_of_animals);
            }
            catch (...){
                animal_count = 0;
            }
            is_valid = animal_count > 0 && animal_count <= max_spawn;
            if (!is_valid) {
				reset_info_window();
				info_r = 2;
				print_error(map_info, info_r, info_c, "Invalid input!");
				print_error(map_info, info_r + 1, info_c, "Enter 1 to " + std::to_string(max_spawn)); 
				print_error(map_info, info_r + 2, info_c, "Press any key to try again.");
                info_r = info_r + 4;
                wgetch(map_info);
            }
        }while (!is_valid);
        animals = new Animal*[animal_count];
        positions = new std::pair<int, int>[animal_count];
        current_animal_position = {-1, -1};

        for (int i = 0; i < animal_count; i++) {
            positions[i] = {-1, -1};
            animal_type = random_number(0, 3);
            if (animal_type == 0) {
                animals[i] = new Monkey();
            }
            else if (animal_type == 1) {
                animals[i] = new Bird();
            }
            else if (animal_type == 2) {
                animals[i] = new Frog();
            }
            else {
                animals[i] = new Fish();
            }

            current_animal = animals[i];
            do {
                r = random_number(min_r, max_r);
                c = random_number(min_c, max_c);
                current_animal_position = {r, c};
                is_valid = is_valid_spawn(current_animal, current_animal_position, positions, i);
            } while (!is_valid);

            positions[i] = current_animal_position;
            current_animal->update_location(r, c);
        }
        delete [] positions;
    }
    has_moved = new bool[animal_count];
    for (int i = 0; i < animal_count; i++) {
        has_moved[i] = false;
    }
}

void AnimalCrossing::apply_animal_weights(int current_animal_index) {
    //int rows = map->get_row();
    int cols = map->get_col();
    int num_vertices = g->get_num_vertices();
    int u_row = 0, u_col = 0, v_row = 0, v_col = 0;
    int v = 0;
    std::pair <int,int> v_position;
    int w = 0;
    Animal* current_animal = animals[current_animal_index];
    Animal* temp_animal = nullptr;
    bool v_occupied = false;
    Node* neighbor = nullptr;
    char u_terrain = 0, v_terrain = 0;
    int animal_index = 0;
    
    for (int u = 0; u < num_vertices; u++) {
        neighbor = g->adjacent_vertices(u)->get_head(); // pulls first neighbor of the list
        // set u location on map (r,c)
        u_row = u/cols;
        u_col = u%cols;
        
        // look at terrain from u to v in current_animal and set weight for every v
        while (neighbor) { //loop until reaches end of neighbor list
            // set v location on map (r,c) 
            v = neighbor->get_vertex_id();
            v_row = v/cols;
            v_col = v%cols;
            v_position = {v_row,v_col};
            
            
            // reset v_occupied and ensure v is not occupied by another animal
            v_occupied = false;
            for (animal_index = 0; animal_index < animal_count; animal_index++) {
                temp_animal = animals[animal_index];
                if (animal_index != current_animal_index && v_position == temp_animal->get_position()) {
                    v_occupied = true;
                    w = INT_MAX;
                }
            }
            // set terrain for u and v if v isn't occupied by other animal.
            if (!v_occupied) {
                u_terrain = map->get_tile_terrain(u_row,u_col);
                v_terrain = map->get_tile_terrain(v_row,v_col);
                //get weight of edge u -> v
                w = current_animal->get_cost_of_edge(u_terrain, v_terrain);
            }
            //set weight
            neighbor->set_weight(w);
            neighbor = neighbor->get_next();
        }
    }
}
std::pair<int*,int> AnimalCrossing::reconstruct_path(const std::pair<bool,int*>path, int target) {
    // check that path exists
    reset_info_window();
    int info_r = 2, info_c = 2;
    
    if (!path.first) {
		print_error(map_info, info_r, info_c, "No Path found!");
        return {nullptr,0};
    }
    int num_vertices = g->get_num_vertices();
    int* pi = path.second;
    int* extracted_path = new int[num_vertices];
    int counter = -1; // set to -1, not 0, so that when it enters the while loop, if s = target its not off by 1
    int v = target;
    // extract path indices into array for easy traversal.
    while (v != -1) { // loops until it finds s (which is points to -1)
        counter++;
        extracted_path[counter] = v;
        v = pi[v];
    }
    int* reconstructed_path = new int[counter + 1];
    int i = 0;
    // invert extracted path
    for (int n = counter; n >= 0; n--) {
        reconstructed_path[i] = extracted_path[n];
        i++;
    }
    // deallocate pi
    delete [] pi;
    delete [] extracted_path;
    return {reconstructed_path,counter + 1}; // returns path going from s to target, and path size.
}
void AnimalCrossing::move_animal(int current_animal_index, std::pair<int*,int> reconstructed_path) {
    if (!reconstructed_path.first || reconstructed_path.second <= 0){
        return;
    }
    Animal* animal = animals[current_animal_index];
    int cols = map->get_col();
    int current_row = reconstructed_path.first[0] / cols;
    int current_col = reconstructed_path.first[0] % cols;
    int path_length = reconstructed_path.second;
    int target_row = reconstructed_path.first[path_length  - 1] / cols;
    int target_col = reconstructed_path.first[path_length  - 1] % cols;
	
	reset_info_window();
    int info_r = 2, info_c = 2;
    std::string current_coords = "(" + std::to_string(current_row) + ", " + std::to_string(current_col) + ")";
    std::string target_coords = "(" + std::to_string(target_row) + ", " + std::to_string(target_col) + ")";

    print_text(map_info, info_r, info_c, "Animal moving: " + animal->get_name());
    print_text(map_info, info_r + 1, info_c, "Source:      " + current_coords);
    print_text(map_info, info_r + 2, info_c, "Destination: " + target_coords);
    print_text(map_info, info_r + 4, info_c, "Press SPACEBAR to move");
    print_text(map_info, info_r + 5, info_c, "one step forward.");

    for (int i = 1; i < path_length; i++) {
        print_text(map_info, info_r + 7, info_c, "Step " + std::to_string(i) + " of " + std::to_string(path_length - 1) + "   ");
        wait_for_spacebar(map_info);
        current_row = reconstructed_path.first[i] / cols;
        current_col = reconstructed_path.first[i] % cols;
        animal->update_location(current_row, current_col);
        map->display(map_inner, animals, animal_count);
    }
    delete [] reconstructed_path.first;
}

AnimalCrossing::AnimalCrossing() {
    reset();
}

AnimalCrossing::~AnimalCrossing() {
    clean_up();
}

void AnimalCrossing::clean_up() {
    
    delete map;
    map = nullptr;
    delete g;
    g = nullptr;
    if (animals){
		for (int i = 0; i < animal_count; i++) {
			delete animals[i];
			animals[i] = nullptr;
		}
	}
    delete [] animals;
    animals = nullptr;
    delete [] has_moved;
    has_moved = nullptr;
    destroy_window(map_inner);
    destroy_window(map_outer);
    destroy_window(map_info);
}

void AnimalCrossing::reset() {
    
	// Create "Load New Game" Window
	generate_load_window();
	// Choose file to load:
	set_filename();
    // Create the map
    generate_map();
    // Generate new graph that matches map structure
    generate_graph();
    // Create Game Window
    generate_game_windows();
    // populate map
    spawn_animals();
    // display map
	display_map();
}

std::string AnimalCrossing::get_filename() {
    return map_filename;
}

void AnimalCrossing::navigate_to_target(int current_animal_index, int v) {
    int u_r = animals[current_animal_index]->get_position().first;
    int u_c = animals[current_animal_index]->get_position().second;
    int cols = map->get_col();
    int u = u_r * cols + u_c;
    apply_animal_weights(current_animal_index);
    std::pair<bool, int*>  shortest_path = g->Dijkstra(u,v);
    bool path_found = shortest_path.first;
    
    if (!path_found) {
        int v_r = v/cols;
        int v_c = v % cols;
        std::string v_location = "(" + std::to_string(v_r) + ", " + std::to_string(v_c) + ")";
        std::string u_location = "(" + std::to_string(u_r) + ", " + std::to_string(u_c) + ")";
        reset_info_window();
        int info_r = 2, info_c = 2;
        print_error(map_info, info_r, info_c, "There is no valid path for ");
        print_error(map_info, info_r + 1, info_c + 3, animals[current_animal_index]->get_name() + " to get from ");        
        print_error(map_info, info_r + 2, info_c + 3, u_location + " to " + v_location);
        print_error(map_info, info_r + 3, info_c, "Press any key to resume");
        wgetch(map_info);
   
        delete [] shortest_path.second;
    }
    else {
        std::pair <int*,int> reconstructed_path = reconstruct_path(shortest_path,v);
        move_animal(current_animal_index, reconstructed_path);
    } 
}

void AnimalCrossing::display_map() {
     map->display(map_inner, animals, animal_count);
    
}

std::pair<int, int> AnimalCrossing::select_target_location() {
    std::string move_flag = "", selected_animal = "", coord_input = "";
    bool is_valid = false, parsed = false;
    int cols = map->get_col();
    int r = -1, c = -1;
    int animal_index = -1, target = -1;
    Animal* current_animal = nullptr;
    std::pair<int, int> target_coords = {-1,-1};
    std::pair<int,int> * positions = new std::pair<int,int>[animal_count];
    
    for (int i = 0; i < animal_count; i++) {
        positions[i] = animals[i]->get_position();
    }

    
    int info_r = 2, info_c = 2;
    reset_info_window();        
    
    do {

		for (int i = 0; i < animal_count; i++) {
			if (!has_moved[i]) {
				move_flag = "";
			}    
			else {
				move_flag = " (moved)";
			}

			std::string move_msg = std::to_string (i+1) + ": " + animals[i]->get_name() + " at (" + std::to_string(animals[i]->get_position().first) +
				"," + std::to_string(animals[i]->get_position().second) + ") " + move_flag;
    
			print_text(map_info, info_r, info_c, move_msg);
			info_r++;
		}    
		
		print_text(map_info, info_r, info_c, "Select the animal that will");
		print_text(map_info, info_r + 1, info_c, "move next: ");
        selected_animal = read_line(map_info, info_r + 1, info_c + 11); 

        try {
            animal_index = std::stoi(selected_animal) - 1;
        }
        catch (...) {
            animal_index = -1;
        }
        is_valid = (animal_index >= 0 && animal_index < animal_count);
        if (!is_valid) {
			reset_info_window();
			info_r = 2;
			print_error(map_info, info_r, info_c, "Invalid entry. Choose a number");
			print_error(map_info, info_r + 1, info_c + 3, "between 1 and " + std::to_string(animal_count));
			print_error(map_info, info_r + 2, info_c, "Press any key to try again.");
            info_r = info_r + 4;
            wgetch(map_info);
        }
    	if (has_moved[animal_index]) {
    		is_valid = false;
    		reset_info_window();
    		info_r = 2;
    		print_error(map_info, info_r, info_c, animals[animal_index]->get_name() + " at (" + std::to_string(animals[animal_index]->get_position().first) + "," + std::to_string(animals[animal_index]->get_position().second) + ")");
    		print_error(map_info, info_r + 1, info_c, "has already moved!");
    		print_error(map_info, info_r + 2, info_c, "Choose a different animal.");
    		print_error(map_info, info_r + 3, info_c, "Press any key to try again.");
    		info_r = info_r + 4;
    		wgetch(map_info);
    	}
    }while (!is_valid);
    current_animal = animals[animal_index];
    
    is_valid = false;
	
	reset_info_window();
	info_r = 2;
    do {
		print_text(map_info, info_r, info_c, "Move " + current_animal->get_name() + " to:");
        print_text(map_info, info_r + 1, info_c, "r: 0-" + std::to_string(map->get_row() - 1) + ", c: 0-" + std::to_string(map->get_col() - 1));
        print_text(map_info, info_r + 3, info_c, "Enter (r,c):");
        coord_input = read_line(map_info, info_r + 3, info_c + 13);
        parsed = parse_coordinates(coord_input, r, c);
        if (!parsed) {
            is_valid = false;
            reset_info_window();
            info_r = 2;
            print_error(map_info, info_r, info_c, "Invalid format!");
			print_error(map_info, info_r + 1, info_c, "Enter coordinates as (r,c).");
			print_error(map_info, info_r + 2, info_c, "Press any key to try again.");
			info_r = info_r + 4;
			wgetch(map_info);
        }
        else {
            target_coords = {r, c};
            is_valid = is_valid_spawn(current_animal, target_coords, positions, animal_count);
            if (!is_valid) {
				reset_info_window();
				info_r = 2;
				print_error(map_info, info_r, info_c, "Invalid or occupied tile for");
				print_error(map_info, info_r + 1, info_c, current_animal->get_name() + "! Try again.");
				print_error(map_info, info_r + 2, info_c, "Press any key to try again.");
				info_r = info_r + 4;
				wgetch(map_info);
            }
        }
    } while (!is_valid);
    target = r * cols + c;
    delete [] positions;
    return {animal_index, target};
}

void AnimalCrossing::game_loop() {
    bool play_again = false, is_valid = true;
    
    std::pair<int, int> selected = {-1,-1};
    int animal_index = -1;
    int target_location = -1;
    std::string user_input = "";
    int info_r = 2, info_c = 2;
    reset_info_window();
    do {
        for (int i = 0; i < animal_count; i++) {
            selected = select_target_location();
            animal_index = selected.first;
            target_location = selected.second;
            navigate_to_target(animal_index, target_location);
            has_moved[animal_index] = true;
        }
		reset_info_window();
		info_r = 2;	
        do {
			print_text(map_info, info_r, info_c,"Would you like to try"); 
			print_text(map_info, info_r + 1, info_c + 3,"another simulation?: "); 
			print_text(map_info, info_r + 2, info_c, "1: Yes"); 
			print_text(map_info, info_r + 3, info_c, "2: No"); 
			print_text(map_info, info_r + 4, info_c, "Enter choice:");
			user_input = read_line(map_info, info_r + 4, info_c + 14); 
			            
			if (user_input == "1") {
				play_again = true;
                is_valid = true;
                clean_up();
                reset();
			}
            else if (user_input == "2") {
				play_again = false;
                is_valid = true;
            }
            else {
				is_valid = false;
                reset_info_window();
				info_r = 2;
				print_error(map_info, info_r, info_c, "Invalid input!");
				print_error(map_info, info_r + 1, info_c, "Enter 1 or 2.");
				print_error(map_info, info_r + 2, info_c, "Press any key to try again.");
				info_r = info_r + 4;                
				wgetch(map_info);
            }
                
        } while (!is_valid);
    }while (play_again);
    
}

