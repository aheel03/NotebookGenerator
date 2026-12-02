bitset<8> b1(string("10101100"));
cout << "b1 = " << b1 << endl;
cout<<(b1&b2)<<(~b1)<<(b1|b2)<<(b1^b2);  // Output: 00101100
b3.set(); // Set all bits
b3.reset();// Reset all bits
b3.flip();// Flip all bits
b3.set(2);// Set a specific bit (index 2)
b3.reset(2);// Reset a specific bit (index 2)
b3.flip(0);// Flip a specific bit (index 0)
// Count number of set bits : b1.count()
// Get value of a specific bit (index 3) : b1[3]
// Convert bitset to unsigned long : b1.to_ulong()
// Convert bitset to unsigned long long : b1.to_ullong()
// Convert bitset to string : b1.to_string()