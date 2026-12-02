int rnd(int a, int b){
    return a + rand() % (b - a + 1);}
int main(int argc, char *argv[]){
    int seed = atoi(argv[1]);
    srand(seed);
    int n = rnd(1, 500);
    cout << n <<endl; }