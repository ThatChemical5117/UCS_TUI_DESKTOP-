### Goals

- DONE: Provide a way to enter, change, and delete product selection
- Interact through the web server to minipulate the database
- Check sales, costs, profits.
- Keep track of orders
- Advances: generate sales charts and other visuals


### Product Structure 

Using the Composite pattern create a "Product" that contains a composite of it's parents.
These "componenets" would be shared since they don't need to change (Flyweight)

example

simple class Component contains information defined in every component 
sub-class Product has the additional member of a vector of pointers to Component and a member call product_code

These take the form of the json object structure likes 

{
    product_code: COSIJSOJ
    name: Advanced Computer
    description: Advanced computer
    price: "price of componenents + 50"
    components = "array of objects"
}

TODO: Implement Currency, Fix Product, Implement an iterator, Implement operator<< override for Product, Implement Adding and subtracting for Currency
