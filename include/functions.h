#ifdef FUNC
#define FUNC

#include <vector>
/*we want to generate a postive unique integer 
//4967295 -> lets have it to be 7 digits long
//4,294,967,295 is the max value we can have 
//Lets have the first 2 digits be 34 to indecate its 
a accountID */
uint32_t genAccountID(const std::vector<int> & accountIDList);


#endif FUNC