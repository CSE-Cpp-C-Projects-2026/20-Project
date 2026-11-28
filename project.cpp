#include<iostream>
#include<fstream>
using namespace std;

class Customer{
   
   int customerID;
   string name;
   long int mobileNo;
   string joiningDate;
   string membershipTier;
          
   public:
   void registerCustomer()
   {
    cout<<"Enter Customer ID: ";
    cin>>customerID;
    cin.ignore();
    cout<<"Enter the name of the Customer: ";
    getline(cin, name);
    cout<<"Enter MobileNo of the Customer: ";
    cin>>mobileNo;
    cin.ignore();
    cout<<"Enter the date: ";
    getline(cin, joiningDate);

    ofstream file("Customer.txt", ios::app);

    file<< customerID << endl;
    file<< name << endl;
    file<< mobileNo << endl;
    file<< joiningDate << endl;
    file<< membershipTier << endl;

    file.close();
    }

   
    void displayCustomerDetails()
    {
    cout<<"Enter Customer ID: "<<customerID<<endl;
    cout<<"Enter the name of the Customer: "<<name<<endl;
    cout<<"Enter MobileNo of the Customer: "<<mobileNo<<endl;
    cout<<"Enter the date: "<<joiningDate<<endl;
    } 
   
    void updateDetails()
    {
        cout<<"Enter New Customer ID: ";
        cin>>customerID;
        cout<<"Enter New Customer Name: ";
        cin.ignore();
        getline(cin, name);
        cout<<"Enter MobileNo of the Customer: ";
        cin>>mobileNo;
        cin.ignore();
        cout<<"Enter the date: ";
        getline(cin, joiningDate);
         
    }

     void readCustomer()
   {
    ifstream fin("Customer.txt");
    while(fin>>customerID)
    {
        fin.ignore();
        getline(fin, name);
        fin>>mobileNo;
        fin.ignore();
        getline(fin, joiningDate);
        getline(fin, membershipTier);
        displayCustomerDetails();
    }

    fin.close();
    }


    void searchCustomer()
    {
        int searchID;
        bool found=true;
        cout<<"Enter search ID of the Customer: ";
        cin>>searchID;

        ifstream fin("Customer.txt");
        while(fin>>customerID)
        {
          fin.ignore();
          getline(fin, name);
          fin>>mobileNo;
          fin.ignore();
          getline(fin, joiningDate);
          if(customerID==searchID)
          {
            cout<<"Customer Found"<<endl;
            displayCustomerDetails();
            found=true;
            break;
          }
          fin.close();
          if(!found)
          {
            cout<<"Customer Not Found"<<endl;
          }
        }

    }
    
};
int main()
{
  Customer c;
  c.registerCustomer();
  c.displayCustomerDetails();

  
  c.updateDetails();
  c.searchCustomer();
  return 0;
}