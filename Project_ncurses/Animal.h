#ifndef CSCI115_ANIMAL_H
#define CSCI115_ANIMAL_H
#include <utility>
#include <string>
#include <climits>

// =============================================================================
// Abstract Parent Class for all animals. 
// =============================================================================
class Animal {
protected:
    // Properties
    int cost_of_edges [5][5] = {};
    char type = 'A';
    std::string name = "Animal";
    std::pair<int,int> position = {-1,-1}; // position is (r,c), not (x,y)
    int impassable_terrain_length = 0;

    // Owned Pointers
    char* impassable_terrain = nullptr;
    
    // Protected Helpers
    /**
     * Pure virtual hook requiring each derived species to populate its 5x5
     * terrain transition cost matrix with species-specific movement weights.
     */
    virtual void set_cost_of_edges() = 0;
    /**
     * Maps a terrain character token to its corresponding matrix index for movement
     * cost lookups.
     *
     * @param terrain - Terrain character token to look up (^, ' ', ", ., or ~).
     * @return Index in 0..4 for a recognized terrain character, or -1 if unrecognized.
     */
    int terrain_index(char terrain);
    
public:
    // Constructors & Destructor
    Animal() = default;
    /**
     * Constructs an Animal with a character token, display name, and starting
     * grid coordinates.
     *
     * @param arg_type - Single-character map token representing the species.
     * @param arg_name - Human-readable species name.
     * @param r - Starting vertical row index on the map (defaults to -1).
     * @param c - Starting horizontal column index on the map (defaults to -1).
     */
    Animal(char arg_type, std::string arg_name, int r = -1, int c = -1);
    /**
     * Virtual destructor that deallocates the dynamic impassable_terrain array
     * and resets the pointer to nullptr.
     */
    virtual ~Animal();

    // Getters and Setters
    std::pair <int,int> get_position () const;
    void update_location (int r, int c);
    char get_type () const;
    std::string get_name () const;
    void set_name(std::string arg_name);
    char* get_impassable_terrain () const;
    int get_impassable_terrain_length () const;
    
    // Movement & Display
    /**
     * Returns the movement cost for transitioning from one terrain tile to an
     * adjacent terrain tile.
     *
     * @param from - Terrain character token of the current tile.
     * @param to - Terrain character token of the destination tile.
     * @return Transition weight from the cost matrix, or INT_MAX if impassable.
     */
    int get_cost_of_edge(char from, char to);
    /**
     * Pure virtual method requiring each derived species to print its identifying
     * details, current (row, col) position, and terrain restrictions to standard output.
     */
    virtual void display () = 0;
};

// =============================================================================
// Monkey 
// =============================================================================

class Monkey : public Animal {
protected:
    /**
     * Configures the 5x5 movement cost matrix for Monkey, marking transitions
     * involving mountains (^) or ocean (~) as INT_MAX.
     */
    virtual void set_cost_of_edges () override;
public:
    /**
     * Default constructor creating a Monkey ('M') at (-1, -1) with its movement
     * cost table and impassable terrain list (^, ~).
     */
    Monkey();
    /**
     * Constructs a Monkey ('M') at the specified map coordinates with its
     * movement cost table and impassable terrain list (^, ~).
     *
     * @param r - Starting vertical row index on the map.
     * @param c - Starting horizontal column index on the map.
     */
    Monkey(int r, int c);
    ~Monkey();
    /**
     * Prints Monkey's species label, token, current (row, col) position, and
     * impassable terrain list to standard output.
     */
    virtual void display() override;
};

// =============================================================================
// Bird 
// =============================================================================

class Bird : public Animal {
protected:
    /**
     * Configures the 5x5 movement cost matrix for Bird, marking transitions
     * involving desert (.) as INT_MAX.
     */
    virtual void set_cost_of_edges () override;
public:
    /**
     * Default constructor creating a Bird ('B') at (-1, -1) with its movement
     * cost table and impassable terrain list (.).
     */
    Bird();
    /**
     * Constructs a Bird ('B') at the specified map coordinates with its
     * movement cost table and impassable terrain list (.).
     *
     * @param r - Starting vertical row index on the map.
     * @param c - Starting horizontal column index on the map.
     */
    Bird(int r, int c);
    ~Bird();
    /**
     * Prints Bird's species label, token, current (row, col) position, and
     * impassable terrain list to standard output.
     */
    virtual void display() override;
};

// =============================================================================
// Frog 
// =============================================================================

class Frog:public Animal {
protected:
    /**
     * Configures the 5x5 movement cost matrix for Frog, marking transitions
     * involving mountains (^) or desert (.) as INT_MAX.
     */
    virtual void set_cost_of_edges () override;
public:
    /**
     * Default constructor creating a Frog ('G') at (-1, -1) with its movement
     * cost table and impassable terrain list (^, .).
     */
    Frog();
    /**
     * Constructs a Frog ('G') at the specified map coordinates with its
     * movement cost table and impassable terrain list (^, .).
     *
     * @param r - Starting vertical row index on the map.
     * @param c - Starting horizontal column index on the map.
     */
    Frog(int r, int c);
    ~Frog();
    /**
     * Prints Frog's species label, token, current (row, col) position, and
     * impassable terrain list to standard output.
     */
    virtual void display() override;
    
};

// =============================================================================
// Fish 
// =============================================================================

class Fish:public Animal {
protected:
    /**
     * Configures the 5x5 movement cost matrix for Fish, allowing movement only
     * into ocean (~) tiles and marking all land transitions as INT_MAX.
     */
    virtual void set_cost_of_edges () override;
public:
    /**
     * Default constructor creating a Fish ('F') at (-1, -1) with its movement
     * cost table and impassable land terrain list (^, ", ., ' ').
     */
    Fish();
    /**
     * Constructs a Fish ('F') at the specified map coordinates with its
     * movement cost table and impassable land terrain list (^, ", ., ' ').
     *
     * @param r - Starting vertical row index on the map.
     * @param c - Starting horizontal column index on the map.
     */
    Fish(int r, int c);
    ~Fish();
    /**
     * Prints Fish's species label, token, current (row, col) position, and
     * impassable terrain list to standard output.
     */
    virtual void display() override;
    
};

#endif //CSCI115_ANIMAL_H
