#ifndef ZP_H
#define ZP_H


typedef struct ZpImpl Zp;

/**
 * @brief Addition p+=q
 * 
 * @param p First operand, will be modified to the resulting value
 * @param q Second operand, not modified
 */
void add (Zp* p, Zp* q);

/**
 * @brief Zp from integer
 * 
 * @param a Integer
 * @return Zp Resulting Zp
 */
Zp* zpFromInt (int a);


/**
 * @brief Output to stdout Zp (for testing)
 * 
 * @param e 
 */
void print(Zp* e);


#endif 