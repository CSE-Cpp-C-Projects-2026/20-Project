#include<iostream>
#include<fstream>
using namespace std;
class Purchase;
class Redemption;
class Customer{
   int customerID;
   string name;
   long int mobileNo;
   string joiningDate;
   string membershipTier;
   bool membershipActive;
          
   public:
   friend class Purchase;
   friend class Redemption;
   void registerCustomer()
   {
    cout<<"Enter Customer ID: ";
    cin>>customerID;
    ifstream fin("Customer.txt");
    int tempID;
    long int tempMobile;
    string tempName, tempDate, tempTier;
    bool tempActive;
    while(fin>>tempID)
    {
        fin.ignore();
        getline(fin, tempName);
        fin>>tempMobile;
        fin.ignore();
        getline(fin, tempDate);
        getline(fin, tempTier);
        fin>>tempActive;
        fin.ignore();
        if(tempID==customerID)
        {
            cout<<"Customer ID already exists!"<<endl;
            fin.close();
            return;
        }
    }
    fin.close();
    cin.ignore();
    cout<<"Enter the name of the Customer: ";
    getline(cin, name);
    if(name.empty())
    {
    cout<<"Name cannot be blank!"<<endl;
    return;
    }
    if(customerID<=0)
    {
    cout<<"Invalid Customer ID!"<<endl;
    return;
    } 
    cout<<"Enter MobileNo of the Customer: ";
    cin>>mobileNo;
    if(mobileNo<=0)
    {
    cout<<"Invalid Mobile Number!"<<endl;
    return;
    }
    cin.ignore();
    cout<<"Enter the date: ";
    getline(cin, joiningDate);
    if(joiningDate.empty())
    {
    cout<<"Joining date cannot be blank!"<<endl;
    return;
    }
    membershipTier="Silver";
    membershipActive=true;
    ofstream file("Customer.txt", ios::app);
    if(!file)
    {
        cout<<"File cannot be opened!"<<endl;
        return;
    }
    file<<customerID<<endl;
    file<<name<<endl;
    file<<mobileNo<<endl;
    file<<joiningDate<<endl;
    file<<membershipTier<<endl;
    file<<membershipActive<<endl;
    file.close();
    cout << "Customer Registered Successfully!"<<endl;
}
   
    void displayCustomerDetails()
    {
    cout<<"Customer ID: "<<customerID<<endl;
    cout<<"Name of the Customer: "<<name<<endl;
    cout<<"MobileNo of the Customer: "<<mobileNo<<endl;
    cout<<"Date: "<<joiningDate<<endl;
    cout<<"Membership tier of the Customer: "<<membershipTier<<endl;
    cout<<"Membership Status: ";
    if(membershipActive)
    {
      cout<<"Active"<<endl;
    }
    else{
      cout<<"Deactive"<<endl;
    }
    } 
   
  
void manageCustomer()
{
    int ids[100], count=0, searchID, choice;
    long int mobiles[100];
    string names[100], dates[100], tiers[100];
    bool status[100];
    ifstream fin("Customer.txt");
    if(!fin)
    {
        cout<<"File cannot be opened!"<<endl;
        return;
    }
    while(count<100 && fin>>ids[count])
    {
        fin.ignore();
        getline(fin, names[count]);
        fin>>mobiles[count];
        fin.ignore();
        getline(fin, dates[count]);
        getline(fin, tiers[count]);
        fin>>status[count];
        fin.ignore();
        count++;
    }
    fin.close();
    cout<<"1. Update Customer Details"<<endl;
    cout<<"2. Change Membership Status"<<endl;
    cout<<"3. Change Membership Tier"<<endl;
    cout<<"Enter Choice: ";
    cin>>choice;
    cout<<"Enter Customer ID: ";
    cin>>searchID;
    bool found = false;
    for(int i=0; i<count; i++)
    {
        if(ids[i]==searchID)
        {
            found=true;
            switch(choice)
            {
                case 1:
                  cin.ignore();
                   cout<<"Enter New Name: ";
                  getline(cin, names[i]);
                  if(names[i].empty())
                  {
                    cout<<"Name cannot be blank!";
                    return;
                  }
                  cout<<"Enter New Mobile Number: ";
                  cin>>mobiles[i];
                  if(mobiles[i]<=0)
                  {
                    cout<<"Invalid Mobile Number!";
                    return;
                  }
                  cin.ignore();
                  cout<<"Enter New Joining Date: ";
                  getline(cin, dates[i]);
                  if(dates[i].empty())
                  {
                    cout<<"Joining Date cannot be blank!";
                    return;
                  }
                  break;
                case 2:
                {
                    int statusChoice;
                    cout<<"1. Activate Membership"<<endl;
                    cout<<"2. Deactivate Membership"<<endl;
                    cout<<"Enter Choice: ";
                    cin>>statusChoice;
                    if(statusChoice==1)
                    {
                      if(status[i])
                      {
                        cout<<"Membership is already active!"<<endl;
                        return;
                      }

                    status[i]=true;
                    }
                    else if(statusChoice==2)
                    {
                      if(!status[i])
                      {
                      cout<<"Membership is already inactive!"<<endl;
                      return;
                      }
                    status[i]=false;
                    }
                    else
                    {
                      cout<<"Invalid Choice!"<<endl;
                      return;
                    }
                    cout<<"Membership Status Changed!"<<endl;
                    break;
                }
                case 3:
                {
                    int tierChoice;
                    cout<<"1. Silver"<<endl<<"2. Gold"<<endl<<"3. Platinum";
                    cout<<"Choose Tier: ";
                    cin>>tierChoice;
                    switch(tierChoice)
                    {
                        case 1: tiers[i]="Silver"; break;
                        case 2: tiers[i]="Gold"; break;
                        case 3: tiers[i]="Platinum"; break;
                        default:
                            cout<<"Invalid Choice!"<<endl;
                            return;
                    }
                    break;
                  }
                default:
                    cout<<"Invalid Choice!"<<endl;
                    return;
            }
            break;
        }
    }
    if(!found)
    {
        cout<<"Customer Not Found!"<<endl;
        return;
    }
    ofstream fout("Customer.txt", ios::trunc);
    if(!fout)
    {
        cout<<"File cannot be opened!"<<endl;
        return;
    }
    for(int i=0; i<count; i++)
    {
        fout<<ids[i]<<endl;
        fout<<names[i]<<endl;
        fout<<mobiles[i]<<endl;
        fout<<dates[i]<<endl;
        fout<<tiers[i]<<endl;
        fout<<status[i]<<endl;
    }
    fout.close();
    if(choice==1)
        cout<<"Customer Details Updated Successfully!"<<endl;
    else if(choice==3)
        cout<<"Membership Tier Updated Successfully!"<<endl;
}
    

   void readCustomer()
   {
    ifstream fin("Customer.txt");
    if(!fin)
   {
    cout<<"File cannot be opened!"<<endl;
    return;
    }

    while(fin>>customerID)
    {
        fin.ignore();
        getline(fin, name);
        fin>>mobileNo;
        fin.ignore();
        getline(fin, joiningDate);
        getline(fin,membershipTier);
        fin>>membershipActive;
        fin.ignore();
        displayCustomerDetails();
    }

    fin.close();
    }

    void searchCustomer()
    {
        int searchID;
        bool found=false;
        cout<<"Enter search ID of the Customer: ";
        cin>>searchID;

        ifstream fin("Customer.txt");
        if(!fin)
        {
        cout<<"File cannot be opened!"<<endl;
        return;
        }
        while(fin>>customerID)
        {
          fin.ignore();
          getline(fin, name);
          fin>>mobileNo;
          fin.ignore();
          getline(fin, joiningDate);
          getline(fin, membershipTier);
          fin>>membershipActive;
          if(customerID==searchID)
          {
            cout<<"Customer Found"<<endl;
            displayCustomerDetails();
            found=true;
            break;
          }

        }
          fin.close();
          if(!found)
          {
            cout<<"Customer Not Found"<<endl;
          
          }
    }  
};
class LoyaltyRule{
  double spendingAmount, silverMultiplier, goldMultiplier, platinumMultiplier, redemptionValue;
  int pointsEarned, expiryDays, rewardID[100], requiredPoints[100], rewardCount;
  string rewardName[100];
  public:
  friend class Purchase;
  LoyaltyRule()
  {
    spendingAmount=100;
    pointsEarned=1;
    silverMultiplier=1.0;
    goldMultiplier=1.5;
    platinumMultiplier=2.0;
    redemptionValue=0.5;
    expiryDays=365;
    rewardCount=0;
  }

  void setPointsRule()
  {
    cout<<"Enter Spending Amount: ";
    cin>>spendingAmount;
    cout<<"Enter Points Earned: ";
    cin>>pointsEarned;
    if(spendingAmount<=0 || pointsEarned<=0)
    {
      cout<<"Invalid Rule";
      return;
    }
    cout<<"Points Rules Updated SUccessfully";
  }

  void tierMultiplier()
  {
    cout<<"Enter Silver Multiplier: ";
    cin>>silverMultiplier;
    cout<<"Enter Gold Multiplier: ";
    cin>>goldMultiplier;
    cout<<"Enter Platinum Multiplier: ";
    cin>>platinumMultiplier;
    if(silverMultiplier<=0 || goldMultiplier<=0 || platinumMultiplier<=0)
    {
      cout<<"Invalid Multipliers";
      return;
    }
    cout<<"Tier Multipliers Updated Successfully";
  }

  void redemptionValues()
  {
    cout<<"Enter reedemption value per points: ";
    cin>>redemptionValue;
    if(redemptionValue<=0)
    {
      cout<<"Invalid Redemption Value";
      return;
    }
    cout<<"Redemption Updated Successfully";
  }
  
  void expiryPoints()
  {
    cout<<"Enter points expiry period in days: ";
    cin>>expiryDays;
    if(expiryDays<=0)
    {
      cout<<"Invalid Expiry Date";
      return;
    }
    cout<<"Expiry Date Updated successfully";
  }
  void reward()
  {
    if(rewardCount>=100)
    {
      cout<<"Reward catalogue is full";
      return;
    }
    cout<<"Enter Reward ID: ";
    cin>>rewardID[rewardCount];
    for(int i=0; i<rewardCount; i++)
    {
      if(rewardID[i]==rewardID[rewardCount])
      {
        cout<<"Reward ID already exists";
        return;
      }
    }
    cin.ignore();
    cout<<"Enter Reward Name: ";
    getline(cin, rewardName[rewardCount]);
    cout<<"Enter Required points: ";
    cin>>requiredPoints[rewardCount];
    if(requiredPoints[rewardCount]<=0)
    {
      cout<<"Invalid Points";
      return;
    }
    rewardCount++;
    cout<<"Rewarded Added Successfully";
  }

  void displayRules()
  {
    cout<<"-----------Loyalty Rules-------------"<<endl;
    cout<<"Spending Amount: "<<spendingAmount<<endl;
    cout<<"Points Earned: "<<pointsEarned<<endl;
    cout<<"Silver Multiplier: "<<silverMultiplier<<endl;
    cout<<"Gold Multiplier: "<<goldMultiplier<<endl;
    cout<<"Platinum Multiplier: "<<platinumMultiplier<<endl;
    cout<<"Redemption Value: "<<redemptionValue<<endl;
    cout<<"Expiry Period: "<<expiryDays<<" Days"<< endl;
  }

  void displayRewards()
  {
    cout<<"----------Reward Catalogue---------------"<<endl;
    if(rewardCount==0)
    {
      cout<<"No rewards available";
      return;
    }
    for(int i=0; i<rewardCount; i++)
    {
      cout<<"Reward ID: "<<rewardID[i]<<endl;
      cout<<"Reward name: "<<rewardName[i]<<endl;
      cout<<"Reward points: "<<requiredPoints[i]<<endl;
    }
  }

  void saveRules()
    {
        ofstream fout("LoyaltyRules.txt");
        if(!fout)
        {
            cout<<"File Cannot Be Opened!";
            return;
        }
        fout<<spendingAmount<<endl;
        fout<<pointsEarned<<endl;
        fout<<silverMultiplier<<endl;
        fout<<goldMultiplier<<endl;
        fout<<platinumMultiplier<<endl;
        fout<<redemptionValue<<endl;
        fout<<expiryDays<<endl;
        fout.close();
        ofstream rewardFile("Rewards.txt");
        if(!rewardFile)
        {
            cout<<"Reward File Cannot Be Opened!";
            return;
        }
        rewardFile << rewardCount << endl;
        for(int i=0; i<rewardCount; i++)
        {
            rewardFile<<rewardID[i] << endl;
            rewardFile<<rewardName[i] << endl;
            rewardFile<<requiredPoints[i] << endl;
        }
        rewardFile.close();
        cout<<"Rules and Rewards Saved Successfully!";
    }

    void loadRules()
    {
        ifstream fin("LoyaltyRules.txt");
        if(fin)
        {
            fin>>spendingAmount;
            fin>>pointsEarned;
            fin>>silverMultiplier;
            fin>>goldMultiplier;
            fin>>platinumMultiplier;
            fin>>redemptionValue;
            fin>>expiryDays;
            fin.close();
        }
        ifstream rewardFile("Rewards.txt");
        if(rewardFile)
        {
            rewardFile>>rewardCount;
            if(rewardCount<0 || rewardCount>100)
                rewardCount=0;
            for(int i=0; i<rewardCount; i++)
            {
                rewardFile>>rewardID[i];
                rewardFile.ignore();
                getline(rewardFile, rewardName[i]);
                rewardFile>>requiredPoints[i];
            }
            rewardFile.close();
        }
    }
};
class Purchase: public Customer{
  int purchaseID, pointsEarned;
  double billAmount, eligibleAmount;
  string purchaseDate;
  LoyaltyRule &rule;
  public:
    Purchase(LoyaltyRule &r) : rule(r)
    {
    }
    void recordPurchase()
  {
    string tier;
    bool active;
    cout<<"Enter Customer ID: ";
    cin>>customerID;
    if(!checkCustomer(customerID, tier, active))
    {
      cout<<"Customer not found";
      return;
    }
    if(!active)
    {
      cout<<"Membership is inactivated";
      return;
    }
    cout<<"Enter Bill amount: ";
    cin>>billAmount;
    cout<<"Enter purchase date: ";
    cin.ignore();
    getline(cin, purchaseDate);
    if(billAmount<=0)
    {
      cout<<"Invalid Bill Amount";
      return;
    }
    eligibleAmount=billAmount;
    double  basePoints = (eligibleAmount / rule.spendingAmount) * rule.pointsEarned;
    double multiplier;
    if(tier=="Silver") multiplier=rule.silverMultiplier;
    else if(tier=="Gold") multiplier=rule.goldMultiplier;
    else if(tier=="Platinum") multiplier=rule.platinumMultiplier;
    else{
      cout<<"Invalid membership tier";
      return;
    }
    pointsEarned=basePoints*multiplier;
    ofstream fout("Purchase.txt", ios::app);
        fout<<customerID<<endl;
        fout<<billAmount<<endl;
        fout<<purchaseDate<<endl;
        fout<<eligibleAmount<<endl;
        fout<<pointsEarned<<endl;
        fout.close();
        ofstream ledger("PointsLedger.txt", ios::app);
        ledger<<customerID<<endl;
        ledger<<purchaseDate<<endl;
        ledger<<pointsEarned<<endl;
        ledger.close();
        cout<<"Purchase recorded successfully!";
        cout<<"Customer ID: "<<customerID<<endl;
        cout<<"Points Earned: "<<pointsEarned<<endl;
    }
  
    bool checkCustomer(int id, string &tier, bool &active)
    {
        ifstream fin("Customer.txt");
        int tempID;
        long int tempMobile;
        string tempName, tempDate, tempTier;
        bool tempActive;
        while (fin >> tempID)
        {
            fin.ignore();
            getline(fin, tempName);
            fin >> tempMobile;
            fin.ignore();
            getline(fin, tempDate);
            getline(fin, tempTier);
            fin >> tempActive;
            if (tempID==id)
            {
                tier=tempTier;
                active=tempActive;
                fin.close();
                return true;
            }
        }
        fin.close();
        return false;
    }

    void displayPurchases()
    {
        ifstream fin("Purchase.txt");
        int id, points;
        double amount, eligible;
        string date;
        while (fin>>id)
        {
            fin >> amount;
            fin.ignore();
            getline(fin, date);
            fin >> eligible;
            fin >> points;
            cout<<"Customer ID: "<<id<<endl;
            cout<<"Bill Amount: "<<amount<<endl;
            cout<<"Purchase Date: "<<date<<endl;
            cout<<"Eligible Amount: "<<eligible<<endl;
            cout<<"Points Earned: "<<points<<endl;
            cout<<"----------------------"<<endl;
        }
        fin.close();
    }

    void displayPointsLedger()
    {
        ifstream fin("PointsLedger.txt");
        int id, points;
        string date;
        while (fin>>id)
        {
            fin.ignore();
            getline(fin, date);
            fin>>points;
            cout<<"Customer ID: "<<id<<endl;
            cout<<"Purchase Date: "<<date<<endl;
            cout<<"Points Earned: "<<points<<endl;
            cout<<"----------------------"<<endl;
        }
        fin.close();
      }
};

class Redemption : public Customer
{
    int rewardID, points, rewardCount;
    int rewardIDs[100], requiredPoints[100];
    string rewardNames[100];
    string date, reason;
    bool findCustomer(int id, string &tier, bool &active)
   {
    ifstream fin("Customer.txt");

    int tempID, tempMobile;
    string tempName, tempDate, tempTier;
    bool tempActive;

    while(fin >> tempID)
    {
        fin.ignore();
        getline(fin, tempName);
        fin >> tempMobile;
        fin.ignore();
        getline(fin, tempDate);
        getline(fin, tempTier);
        fin >> tempActive;
        fin.ignore();

        if(tempID == id)
        {
            tier = tempTier;
            active = tempActive;
            fin.close();
            return true;
        }
    }

    fin.close();
    return false;
}
    void loadRewards()
    {
        ifstream fin("Rewards.txt");
        rewardCount = 0;

        if(!fin)
        {
            cout << "Rewards file cannot be opened!" << endl;
            return;
        }

        fin >> rewardCount;

        if(rewardCount < 0 || rewardCount > 100)
        {
            rewardCount = 0;
            fin.close();
            return;
        }

        for(int i = 0; i < rewardCount; i++)
        {
            fin >> rewardIDs[i];
            fin.ignore();
            getline(fin, rewardNames[i]);
            fin >> requiredPoints[i];
        }

        fin.close();
    }

    int getBalance(int id)
    {
        ifstream fin("PointsLedger.txt");
        int tempID, tempPoints, balance = 0;
        string tempDate;

        if(!fin)
            return 0;

        while(fin >> tempID)
        {
            fin.ignore();
            getline(fin, tempDate);
            fin >> tempPoints;
            fin.ignore();

            if(tempID == id)
                balance += tempPoints;
        }

        fin.close();
        return balance;
    }

    void saveLedger(int id, int pointChange, string transactionDate)
    {
        ofstream ledger("PointsLedger.txt", ios::app);

        if(!ledger)
        {
            cout << "Points ledger cannot be opened!" << endl;
            return;
        }

        ledger << id << endl;
        ledger << transactionDate << endl;
        ledger << pointChange << endl;
        ledger.close();
    }

    void saveAdjustment(string type, int id, int referencePurchaseID,
                        int pointChange, string transactionDate,
                        string adjustmentReason)
    {
        ofstream fout("Adjustments.txt", ios::app);

        if(!fout)
        {
            cout << "Adjustments file cannot be opened!" << endl;
            return;
        }

        fout << type << endl;
        fout << id << endl;
        fout << referencePurchaseID << endl;
        fout << pointChange << endl;
        fout << transactionDate << endl;
        fout << adjustmentReason << endl;
        fout.close();
    }

public:

    void displayRewards()
    {
        loadRewards();

        if(rewardCount == 0)
        {
            cout << "No rewards available!" << endl;
            return;
        }

        cout << "\nAvailable Rewards\n";

        for(int i = 0; i < rewardCount; i++)
        {
            cout << "\nReward ID: " << rewardIDs[i] << endl;
            cout << "Reward Name: " << rewardNames[i] << endl;
            cout << "Required Points: " << requiredPoints[i] << endl;
        }
    }

    void displayBalance()
    {
        cout << "Enter Customer ID: ";
        cin >> customerID;

        string tier;
        bool active;

        if(!findCustomer(customerID, tier, active))
        {
            cout << "Customer not found!" << endl;
            return;
        }

        cout << "Points Balance: " << getBalance(customerID) << endl;
    }

    void redeemReward()
    {
        cout << "Enter Customer ID: ";
        cin >> customerID;

        string tier;
        bool active;

        if(!findCustomer(customerID, tier, active))
        {
            cout << "Customer not found!" << endl;
            return;
        }

        if(!active)
        {
            cout << "Membership is inactive!" << endl;
            return;
        }

        loadRewards();

        if(rewardCount == 0)
        {
            cout << "No rewards available!" << endl;
            return;
        }

        cout << "Enter Reward ID: ";
        cin >> rewardID;

        int index = -1;

        for(int i = 0; i < rewardCount; i++)
        {
            if(rewardIDs[i] == rewardID)
            {
                index = i;
                break;
            }
        }

        if(index == -1)
        {
            cout << "Reward not found!" << endl;
            return;
        }

        points = requiredPoints[index];
        int balance = getBalance(customerID);

        if(balance < points)
        {
            cout << "Insufficient points!" << endl;
            cout << "Available Points: " << balance << endl;
            return;
        }

        cout << "Enter Redemption Date: ";
        cin.ignore();
        getline(cin, date);

       
        ofstream fout("Redemption.txt", ios::app);
        if(!fout)
        {
            cout << "Redemption file cannot be opened!" << endl;
            return;
        }

        fout << customerID << endl;
        fout << rewardID << endl;
        fout << rewardNames[index] << endl;
        fout << points << endl;
        fout << date << endl;
        fout.close();
        saveLedger(customerID, -points, date);
        cout << "Reward Redeemed Successfully!" << endl;
        cout << "Points Used: " << points << endl;
        cout << "Remaining Points: " << getBalance(customerID) << endl;
    }

    void recordAdjustment(string type, bool correction)
    {
        cout << "Enter Customer ID: ";
        cin >> customerID;

        string tier;
        bool active;

        if(!findCustomer(customerID, tier, active))
        {
            cout << "Customer not found!" << endl;
            return;
        }

        int referencePurchaseID = 0;
        cout << "Enter related Purchase ID (0 if not applicable): ";
        cin >> referencePurchaseID;

        cout << "Enter Points ";
        if(correction)
            cout << "(positive to add, negative to deduct): ";
        else
            cout << "to deduct: ";
        cin >> points;

        if(!correction && points <= 0)
        {
            cout << "Points must be positive!" << endl;
            return;
        }

        if(correction && points == 0)
        {
            cout << "Correction cannot be zero!" << endl;
            return;
        }

        int change = correction ? points : -points;
        int balance = getBalance(customerID);

        if(balance + change < 0)
        {
            cout << "Insufficient points for this adjustment!" << endl;
            cout << "Available Points: " << balance << endl;
            return;
        }

        cout << "Enter Date: ";
        cin.ignore();
        getline(cin, date);

        cout << "Enter Reason: ";
        getline(cin, reason);

        saveLedger(customerID, change, date);
        saveAdjustment(type, customerID, referencePurchaseID, change, date, reason);

        cout << type << " recorded successfully!" << endl;
        cout << "New Points Balance: " << getBalance(customerID) << endl;
    }

    void pointsAdjustment()
    {
        int choice;

        cout << "\n1. Points Expiry" << endl;
        cout << "2. Points Correction" << endl;
        cout << "3. Points Reversal" << endl;
        cout << "4. Refund Points" << endl;
        cout << "Enter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                recordAdjustment("Expiry", false);
                break;

            case 2:
                recordAdjustment("Correction", true);
                break;

            case 3:
                recordAdjustment("Reversal", false);
                break;

            case 4:
                recordAdjustment("Refund", false);
                break;

            default:
                cout << "Invalid Choice!" << endl;
        }
    }
};



int main()
{
  Customer First;
  LoyaltyRule rule;
  Redemption redeem;
  Purchase Product(rule);
  rule.loadRules();
  int choice;
     cout<<"-------------Customer Management------------------         "<<endl;
      cout<<"1. Register Customer"<<endl<<"2. Display Customers"<<endl<<"3. Search Customer"<<endl<<"4. Update Customer"<<endl;
      cout<<"5. Change Membership Status"<<endl<<"6. Change Membership Tier"<<endl;
      cout<<"---------- Reward Rule Configuration --------"<<endl;
      cout<<"7. Set Points Rule"<<endl;cout<<"8. Set Tier Multipliers"<<endl<<"9. Set Redemption Value"<<endl<<"10. Set Expiry Period"<<endl;
      cout<<"11. Add Reward"<<endl<<"12. Display Loyalty Rules"<<endl<<"13. Display Rewards"<<endl<<"14. Save Rules and Rewards"<<endl;
      cout<<"-------------Product Purchase-----------------"<<endl;
      cout<<"15. Record Purchase"<<endl<<"16. Display Purchases"<<endl<<"17. Display Points Ledger"<<endl;
      cout<<"18. Display Rewards"<<endl<<"19. Display Points Balance"<<endl<<"20. Redeem Reward"<<endl<<"21. Points Adjustment"<<endl;
      cout<<"22. Exit"<<endl;
      do{
      cout<<"Enter choice:";
      cin>>choice;
      switch(choice)
      {
        case 1:
          First.registerCustomer();  
          break;
        case 2:
          First.readCustomer();
          break;
        case 3:
          First.searchCustomer();
          break;
        case 4:
        case 5:
        case 6:
          First.manageCustomer();
          break;
        case 7:
          rule.setPointsRule();
          break;
        case 8:
          rule.tierMultiplier();
          break;
        case 9:
          rule.redemptionValues();
          break;
        case 10:
          rule.expiryPoints();
          break;
        case 11:
          rule.reward();
          break;
        case 12:
          rule.displayRules();
          break;
        case 13:
          rule.displayRewards();
          break;
        case 14:
          rule.saveRules();
          break;
        case 15:
          Product.recordPurchase();
          break;
        case 16:
          Product.displayPurchases();
          break;
        case 17:
          Product.displayPointsLedger();
          break; 
        case 18:
          redeem.displayRewards();
          break;
        case 19:
          redeem.displayBalance();
          break;
        case 20:
          redeem.redeemReward();
          break;
        case 21:
          redeem.pointsAdjustment();
          break;      
        case 22:
          cout<<"Exit";
          break;  
          default:
            cout<<"Invalid Choice"<<endl; 
      }
  }while(choice!=22);
  return 0;
}