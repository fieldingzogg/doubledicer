
/******************************************************************************
*******************************************************************************/

#include <stdio.h>
#include <cstring>
#include <cinttypes>
#include <vector> 

//// smart names // testing edge cases// c++ features to smooth not overcomplicate 

typedef struct {
    uint64_t sign; ///sign  x 
    uint64_t exponent; ///exponent   y
    uint64_t mantissa; ///mantissa z
    uint64_t allbits;///full 64 bits in uint64
    double original;////stored original double value 
}DicedDouble;

class DoubleofIntrigue{
    
private:    
    
    DicedDouble workingDouble;
    uint64_t copydoubletoint(double source){
    uint64_t depositbox = 0;
    workingDouble.original = source;
    
    memcpy(&depositbox, &source, sizeof(source));
    
    return depositbox;
    }
    
    DicedDouble parsebits(uint64_t deposit){
    
    workingDouble.allbits = deposit; 
    workingDouble.sign = deposit >> 63;
    workingDouble.exponent = deposit >> 52 & 0x7ff;
    workingDouble.mantissa = deposit & 0xfffffffffffff;
    
    return workingDouble;
   
    }
    void binaryprint(uint64_t bits){
    
    for(int i = 0; i < 64; i++){
       
       int a = bits>> (63-i) & 1; 
      
      
        printf("%d",a);
    }
    
    printf("\n \n");

    }
   
    void Doitall(DicedDouble c){
         
        printf("\nCURRENT FIGURE =  %.17f \n",c.original);
        printS(c);
        printE(c);
        printM(c);
        printBits(c); 
    }
   
    std::vector<DicedDouble>listofinputs;
     
    void writein(){
       
        double input1 =0;
        double input2 = 0;
        int quant = 0;
    
        uint64_t full64bits = 0; 
        printf("How many Doubles are of interest?\n");
        
        scanf("%d",&quant);
       
        listofinputs.resize(quant);
        for( int i = 0 ; i <listofinputs.size(); i++){
            
            printf("Enter Numerator : ");
            scanf("%lf", &input1);
            
            printf("Enter Denomninator : ");
            scanf("%lf", &input2);
            
            printf("\n\n");
            
            double INP = input1/input2;
            full64bits = copydoubletoint(INP);
            DicedDouble data1 = parsebits(full64bits);
            listofinputs[i] = data1;
        }
        
    }

    void printout(){
        
        for(int i = 0; i< listofinputs.size(); i++){
            Doitall(listofinputs[i]);
        }
    }

public:
    
    DoubleofIntrigue(){
        
        workingDouble = {}; 
        
    }
     void printS(DicedDouble c) {
        
        printf("S = %" PRIu64 "\n", c.sign);
    }
    
    void printE(DicedDouble c) {
        
        printf("E = %" PRIu64 "\n", c.exponent);
    }
    
    void printM(DicedDouble c) {
        
        printf("M = %" PRIu64 "\n", c.mantissa);
    }
    
    void printBits(DicedDouble c){
        
        binaryprint(c.allbits);
    }
    
    void run(){
        
        writein(); 
        printout();
    }
    
};


int main(){
    
    printf("welcome to the classified double dicer\n");
    
    DoubleofIntrigue data;
    data.run();
 
    return 0;
}
