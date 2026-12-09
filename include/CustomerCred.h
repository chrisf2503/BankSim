#ifdef CUST
#define CUST
class Customer{
    private:
        const uint32_t id;
        std::string first_name, last_name;
        std::string password; //Lets try to encrypt this with a function
        std::string email;
}
#endif CUST