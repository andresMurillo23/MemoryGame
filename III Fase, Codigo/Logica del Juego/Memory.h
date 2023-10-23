/**
 * Memory Game 
 * Grupo 3 (Fco. Arroyo)
 * Tatiana Paramo 
 *  Isabella Rodriguez
 *  Andres Murillo
**/

#ifndef _MEMORY
#define _MEMORY
 class Memory {
   public:
      Memory ( int = 16);		// Create the memoryMatrix, it uses malloc
      Memory ( int, long );		// Create the memoryMatrix, uses initial value
      ~Memory ();				// Destroy the memory game matrix, free
      void allSet( long );		// Set the entire vector to specific value
      void set( int,  long );		// Set a position with specific value
      long get( int);			// Get a specific position
      void print();				// Print the vector to stdout
      long verify(int,int);    // Verify game cards
      void fillMatrix(); 
      int completeMatrix();
   private:
      int size; 
      long * matrix;			// vector address
 };
 #endif
