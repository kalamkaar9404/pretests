#include <iostream>
#include <iomanip>
using namespace std;
int main() {
  int Vals[] = {7,12,15,33,1,28,49,11,36,20,44,3};
  int Result =0;
  int I = 0;
  int iteration = 0;

  while (Result<100) {
    iteration++;
    I %= 12;
    
    cout<< "Iteration "<<iteration<<":"<<endl;
    cout<< "  I = " <<I<< ", Vals[" << I << "] = " << Vals[I]<<endl;
    
    if (Vals[I]>30) {
      int oldRes=Result;
      Result+= 3 * Vals[I];
      cout<<"  Vals[" << I << "] > 30: Result = "<<oldRes<<" + 3*"<<Vals[I]<< " = " <<Result<<endl;
      I += 6;
    } else {
      int oldRes = Result;
      Result += 2 * Vals[I];
      cout << "  Vals[" << I << "] <= 30: Result = " << oldRes<< " + 2*" << Vals[I] << " = " <<Result<<endl;
      I += 3;
    }
   cout<<"  Next I = " <<I<<endl<<endl;
  }
  
  cout<< "Loop exits: Result = " << Result << " >= 100" <<endl;
  cout << "Final values: Result = " << Result << ", I = " << I <<endl;
  
  return 0;
}
