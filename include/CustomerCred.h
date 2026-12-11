#ifdef CUST
#define CUST
class Customer{
    private:
        const uint32_t customer_id;
        const uint32_t account_id;
        std::string fullName;
        std::string password; //Lets try to encrypt this with a function
        std::string email;

    public:
        Customer();
        explicit Customer(const uint32_t &id);
        Customer(
            const uint32_t &id, const uint32_t & account_id, 
            const std::string & fullname, const std::string & password,
            const std::string & email
        );
        //Setters
        void setCustomerId();
        void setAccountId();
        void setFullName();
        void setPassword();//Here we want to encrypt the email
        void setEmail();
        
        //Getters
        uint32_t getCustomerId() const;
        uint32_t getAccountId() const;
        std::string getFullname() const;
        std::string getPassword() const; //password should be encrypted by then
        std::string getEmail() const;
        //Operator Overrider
        bool operator== (const Customer &comp) const;

}
template<>
//this gives the object a hash_value
struct std::hash<Customer> {
    std::size_t operator()(const Customer& cust) const {
        return std::hash<uint32_t>{}(cust.customer_id);
    }
};
#endif CUST