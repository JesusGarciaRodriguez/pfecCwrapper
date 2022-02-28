#ifndef PAIR_H
#define PAIR_H

#include <g1.h>
#include <g2.h> 
#include <g3.h> 


/**
 * @brief Pairing operation result=e(a,b). Result is a generated G3 element that must be freed after use
 * 
 * @param a First operand (G1)
 * @param b Second operand (G2)
 */
G3* pair(const G1 *a, const G2 *b);

/**
 * @brief Multi-pairing operation result=PI(e(a_i,b_i)). Result is a generated G3 element that must be freed after use
 *  
 * 
 * @param a Array of operands from G1
 * @param b Array of operands from G2
 * @param n Number of elements
 */
G3* multipair(const G1 *a[], const G2 *b[], int n); 


#endif 