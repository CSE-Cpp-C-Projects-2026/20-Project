#include<iostream>
#include<string>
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
    if(customerID<=0)
   {
     cout<<"Invalid Customer ID!"<<endl;
     return;
   }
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
}
    
  

  int totalPointsEarned(int id)
  {
    ifstream fin("Purchase.txt");

    int purchaseID, customerID, points;
    double amount, eligible;
    string date;

    int total = 0;

    while(fin >> purchaseID)
    {
        fin >> customerID;
        fin >> amount;

        fin.ignore();
        getline(fin, date);

        fin >> eligible;
        fin >> points;
        fin.ignore();

        if(customerID == id)
        {
            total += points;
        }
    }

    fin.close();
    return total;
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

    void updateTierByID(int id, int totalPoints)
   {
    int ids[100], count = 0;
    long int mobiles[100];

    string names[100], dates[100], tiers[100];
    bool status[100];

    ifstream fin("Customer.txt");
    if(!fin)
   {   
      cout<<"Customer file cannot be opened!"<<endl;
      return;
   }
    while(count < 100 && fin >> ids[count])
    {
        fin.ignore();

        getline(fin, names[count]);

        fin >> mobiles[count];
        fin.ignore();

        getline(fin, dates[count]);
        getline(fin, tiers[count]);

        fin >> status[count];
        fin.ignore();

        count++;
    }

    fin.close();

    for(int i = 0; i < count; i++)
    {
        if(ids[i] == id)
        {
            if(totalPoints >= 500)
                tiers[i] = "Platinum";
            else if(totalPoints >= 100)
                tiers[i] = "Gold";
            else
                tiers[i] = "Silver";
        }
    }

    ofstream fout("Customer.txt", ios::trunc);
    if(!fout)
   {
      cout<<"Customer file cannot be opened!"<<endl;
      return;
   }
    for(int i = 0; i < count; i++)
    {
        fout << ids[i] << endl;
        fout << names[i] << endl;
        fout << mobiles[i] << endl;
        fout << dates[i] << endl;
        fout << tiers[i] << endl;
        fout << status[i] << endl;
    }

    fout.close();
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

  bool purchaseExists(int id)
  {
    ifstream fin("Purchase.txt");
    int tempPurchaseID, tempCustomerID, tempPoints;
    double tempAmount, tempEligible;
    string tempDate;
    while(fin >> tempPurchaseID)
    {
        fin >> tempCustomerID;
        fin >> tempAmount;
        fin.ignore();
        getline(fin, tempDate);
        fin >> tempEligible;
        fin >> tempPoints;
        fin.ignore();
        if(tempPurchaseID == id)
        {
            fin.close();
            return true;
        }
    }
    fin.close();
    return false;
  }

  void recordPurchase()
  {
    cout<<"Enter Purchase ID: ";
    cin>>purchaseID;
    if(purchaseID<=0)
    {
      cout<<"Invalid Purchase ID!"<<endl;
      return;
    }
    if(purchaseExists(purchaseID))
    {
      cout<<"Purchase ID already exists!"<<endl;
      return;
    }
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
    if(billAmount<=0)
    {
     cout<<"Invalid Bill Amount"<<endl;
     return;
    }
    cout<<"Enter purchase date: ";
    cin.ignore();
    getline(cin, purchaseDate);
    if(purchaseDate.empty())
    {
      cout<<"Purchase date cannot be blank!"<<endl;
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
    if(!fout)
    {
    cout<<"Purchase file cannot be opened!"<<endl;
    return;
    }
        fout<<purchaseID<<endl;
        fout<<customerID<<endl;
        fout<<billAmount<<endl;
        fout<<purchaseDate<<endl;
        fout<<eligibleAmount<<endl;
        fout<<pointsEarned<<endl;
        fout.close();
        ofstream ledger("PointsLedger.txt", ios::app);
        if(!ledger)
        {
            cout<<"Ledger will not opened"<<endl;
            return;
        }
        ledger<<customerID<<endl;
        ledger<<purchaseDate<<endl;
        ledger<<pointsEarned<<endl;
        ledger.close();
        int total = totalPointsEarned(customerID);
        updateTierByID(customerID, total);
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
        int pID,id, points;
        double amount, eligible;
        string date;
        while (fin>>pID)
        {
            fin>>id;
            fin>>amount;
            fin.ignore();
            getline(fin, date);
            fin>>eligible;
            fin>>points;
            cout<<"Purchase ID: "<<pID<<endl;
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
        cout<<endl<<"Available Rewards"<<endl;
        for(int i = 0; i < rewardCount; i++)
        {
            cout<<endl<<"Reward ID: "<<rewardIDs[i]<<endl;
            cout<<"Reward Name: "<<rewardNames[i]<<endl;
            cout<<"Required Points: "<<requiredPoints[i]<<endl;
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
            cout<<"Customer not found!"<<endl;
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
        if(date.empty())
        {
          cout << "Redemption date cannot be blank!" << endl;
          return;
        }
        ofstream fout("Redemption.txt", ios::app);
        if(!fout)
        {
            cout << "Redemption file cannot be opened!" << endl;
            return;
        }
        fout<<customerID<<endl;
        fout<<rewardID<<endl;
        fout<<rewardNames[index]<<endl;
        fout<<points<<endl;
        fout<<date<<endl;
        fout.close();
        saveLedger(customerID, -points, date);
        cout<<"Reward Redeemed Successfully!"<<endl;
        cout<<"Points Used: "<<points<<endl;
        cout<<"Remaining Points: "<<getBalance(customerID)<<endl;
    }
    
  bool checkPurchase(int pID, int id)
  {
    ifstream fin("Purchase.txt");
    int tempPurchaseID, tempCustomerID, tempPoints;
    double tempAmount, tempEligible;
    string tempDate;
    while(fin >> tempPurchaseID)
    {
        fin >> tempCustomerID;
        fin >> tempAmount;
        fin.ignore();
        getline(fin, tempDate);
        fin >> tempEligible;
        fin >> tempPoints;
        fin.ignore();
        if(tempPurchaseID == pID && tempCustomerID == id)
        {
            fin.close();
            return true;
        }
    }
    fin.close();
    return false;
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
        if(referencePurchaseID < 0)
        {
          cout<<"Invalid Purchase ID!"<<endl;
           return;
          }
        if(referencePurchaseID != 0 &&!checkPurchase(referencePurchaseID, customerID))
        {
          cout<<"Purchase ID not found for this customer!"<<endl;
          return;
        }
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
            cout<<"Insufficient points for this adjustment!"<<endl;
            cout<<"Available Points: "<<balance<<endl;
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
        cout<<endl<<"1. Points Expiry"<<endl;
        cout<<"2. Points Correction"<<endl;
        cout<<"3. Points Reversal"<<endl;
        cout<<"4. Refund Points"<<endl;
        cout<<"Enter Choice: ";
        cin>>choice;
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
                cout<<"Invalid Choice!"<<endl;
        }
    }
};

class Reports
{
    int ids[100], count;
    string names[100], dates[100], tiers[100];
    long int mobiles[100];
    bool active[100];
    void loadCustomers()
    {
        count = 0;
        ifstream fin("Customer.txt");
        if(!fin)
            return;
        while(count < 100 && fin >> ids[count])
        {
            fin.ignore();
            getline(fin, names[count]);
            fin >> mobiles[count];
            fin.ignore();
            getline(fin, dates[count]);
            getline(fin, tiers[count]);
            fin >> active[count];
            fin.ignore();
            count++;
        }
        fin.close();
    }
    int findIndex(int id)
    {
        for(int i=0; i<count; i++)
            if(ids[i] == id)
                return i;
        return -1;
    }

    int earnedPoints(int id)
    {
        ifstream fin("Purchase.txt");
        int customerID, purchaseID, points, total = 0;
        double amount, eligible;
        string date;

        while(fin >> purchaseID)
        {
            fin>>customerID;
            fin >> amount;
            fin.ignore();
            getline(fin, date);
            fin >> eligible >> points;
            fin.ignore();

            if(customerID==id)
                total += points;
        }
        fin.close();
        return total;
    }

    int currentBalance(int id)
    {
        ifstream fin("PointsLedger.txt");
        int tempID, points, total = 0;
        string date;
        while(fin >> tempID)
        {
            fin.ignore();
            getline(fin, date);
            fin >> points;
            fin.ignore();
            if(tempID == id)
            {
                total += points;
            }
        }
        fin.close();
        return total;
    }

public:
    void customerPointsReport()
    {
        loadCustomers();
        if(count == 0)
        {
            cout << "No customer records found!" << endl;
            return;
        }
        int id;
        cout << "Enter Customer ID: ";
        cin >> id;
        int index = findIndex(id);
        if(index == -1)
        {
            cout << "Customer not found!" << endl;
            return;
        }
        cout<<endl<<"--- Customer Points Report ---"<<endl;
        cout<<"Customer ID: " << ids[index]<<endl;
        cout<<"Name: " << names[index]<<endl;
        cout<<"Membership Tier: "<<tiers[index]<<endl;
        cout<<"Membership Status: "<<(active[index] ? "Active" : "Inactive")<<endl;
        cout<<"Total Points Earned: "<<earnedPoints(id)<<endl;
        cout<<"Current Points Balance: "<<currentBalance(id)<<endl;
    }

    void tierWiseReport()
    {
        loadCustomers();
        int silver = 0, gold = 0, platinum = 0;
        for(int i=0; i<count; i++)
        {
            if(tiers[i] == "Silver") silver++;
            else if(tiers[i] == "Gold") gold++;
            else if(tiers[i] == "Platinum") platinum++;
        }
        cout<<endl<<"--- Tier-wise Customer Report ---"<<endl;
        cout<<"Silver Customers: "<<silver<<endl;
        cout<<"Gold Customers: "<<gold<<endl;
        cout<<"Platinum Customers: "<<platinum<<endl;
        cout<<"Total Customers: "<<count<<endl;
    }

    void topCustomersReport()
    {
        loadCustomers();
        if(count == 0)
        {
            cout<<"No customer records found!"<<endl;
            return;
        }
        int points[100];
        bool used[100] = {false};
        for(int i = 0; i < count; i++)
            points[i] = earnedPoints(ids[i]);
        cout<<endl<<"--- Top 5 Customers by Points Earned ---"<<endl;
        int limit = count < 5 ? count : 5;
        for(int rank = 1; rank <= limit; rank++)
        {
            int best = -1;
            for(int i = 0; i < count; i++)
            {
                if(!used[i] && (best == -1 || points[i] > points[best]))
                    best = i;
            }
            if(best == -1) break;
            used[best] = true;
            cout<<rank <<". "<< names[best];
            cout<<" (Customer ID: " << ids[best]<<") - Points Earned: "<<points[best]<<endl;
        }
    }

    void pointsSummaryReport()
    {
        int earned = 0, redeemed = 0, expired = 0;
        int id, points, rewardID;
        double amount, eligible;
        string date, rewardName, type, reason;
        ifstream purchaseFile("Purchase.txt");
        while(purchaseFile >> id)
        {
            purchaseFile >> amount;
            purchaseFile.ignore();
            getline(purchaseFile, date);
            purchaseFile >> eligible >> points;
            purchaseFile.ignore();
            earned += points;
        }
        purchaseFile.close();
        ifstream redemptionFile("Redemption.txt");
        while(redemptionFile >> id)
        {
            redemptionFile >> rewardID;
            redemptionFile.ignore();
            getline(redemptionFile, rewardName);
            redemptionFile >> points;
            redemptionFile.ignore();
            getline(redemptionFile, date);
            redeemed += points;
        }
        redemptionFile.close();
        ifstream adjustmentFile("Adjustments.txt");
        while(getline(adjustmentFile, type))
        {
            if(!(adjustmentFile >> id)) break;
            adjustmentFile >> rewardID >> points;
            adjustmentFile.ignore();
            getline(adjustmentFile, date);
            getline(adjustmentFile, reason);

            if(type == "Expiry")
            {
                if(points < 0) expired += -points;
                else expired += points;
            }
        }
        adjustmentFile.close();
        cout<<endl<<"--- Points Summary Report ---" << endl;
        cout << "Total Points Earned: " << earned << endl;
        cout << "Total Points Redeemed: " << redeemed << endl;
        cout << "Total Points Expired: " << expired << endl;
    }

    void redemptionReport()
    {
        ifstream fin("Redemption.txt");
        if(!fin)
        {
            cout << "Redemption file cannot be opened!" << endl;
            return;
        }
        int id, rewardID, points;
        string rewardName, date;
        bool found = false;
        cout<<endl<< "--- Redemption Report ---" << endl;
        while(fin >> id)
        {
            fin >> rewardID;
            fin.ignore();
            getline(fin, rewardName);
            fin >> points;
            fin.ignore();
            getline(fin, date);
            cout<<"Customer ID: "<<id<<endl;
            cout<<"Reward ID: "<<rewardID<<endl;
            cout<<"Reward Name: "<<rewardName<<endl;
            cout<<"Points Used: "<<points<<endl;
            cout<<"Redemption Date: "<<date<<endl;
            cout<<"------------------------"<<endl;
            found = true;
        }
        fin.close();
        if(!found)
            cout<<"No redemption records found!"<<endl;
    }

    void showReports()
    {
        int choice;
            cout<<"--------- Reports ---------" << endl;
            cout<<"1. Customer Points Report"<<endl;
            cout<<"2. Tier-wise Customer Report"<<endl;
            cout<<"3. Top 5 Customers"<<endl;
            cout<<"4. Points Summary Report"<<endl;
            cout<<"5. Redemption Report"<<endl;
            cout<<"6. Back to Main Menu"<<endl;
            do{
            cout<<"Enter Choice of thr reports: ";
            cin >> choice;
            switch(choice)
            {
                case 1: customerPointsReport(); break;
                case 2: tierWiseReport(); break;
                case 3: topCustomersReport(); break;
                case 4: pointsSummaryReport(); break;
                case 5: redemptionReport(); break;
                case 6: break;
                default: cout << "Invalid Choice!" << endl;
            }
        } while(choice != 6);
    }
};

class FileValidation
{
public:
    void validateCustomerFile()
    {
        ifstream fin("Customer.txt");
        if(!fin)
        {
            cout << "Customer.txt cannot be opened!" << endl;
            return;
        }
        int id, active, count = 0;
        long int mobile;
        string name, date, tier;
        while(fin >> id)
        {
            fin.ignore();
            if(!getline(fin, name) || !(fin >> mobile))
            {
                cout << "Incomplete Customer record!" << endl;
                fin.close();
                return;
            }
            fin.ignore();
            if(!getline(fin, date) || !getline(fin, tier) || !(fin >> active))
            {
                cout << "Incomplete Customer record!" << endl;
                fin.close();
                return;
            }
            fin.ignore();
            if(id <= 0 || name.empty() || mobile <= 0 || date.empty() ||
               (tier != "Silver" && tier != "Gold" && tier != "Platinum") ||
               (active != 0 && active != 1))
            {
                cout << "Invalid Customer record " << count + 1 << endl;
                fin.close();
                return;
            }
            count++;
        }
        fin.close();
        cout << "Customer.txt is valid. Records: " << count << endl;
    }
   
void validatePurchaseFile()
{
    ifstream fin("Purchase.txt");
    if(!fin)
    {
        cout<<"Purchase.txt cannot be opened!"<<endl;
        return;
    }
    int purchaseID, customerID, points, count=0;
    double amount, eligible;
    string date;
    while(fin >> purchaseID)
    {
        if(!(fin >> customerID >> amount))
        {
            cout<<"Incomplete Purchase record!"<<endl;
            fin.close();
            return;
        }
        fin.ignore();
        if(!getline(fin, date) ||
           !(fin >> eligible >> points))
        {
            cout<<"Incomplete Purchase record!"<<endl;
            fin.close();
            return;
        }
        fin.ignore();
        if(purchaseID<=0 || customerID<=0 ||amount<=0 || date.empty() ||eligible<0 || points<0)
        {
            cout<<"Invalid Purchase record "<<count+1<<endl;
            fin.close();
            return;
        }
        count++;
       }
      fin.close();
        cout<<"Purchase.txt is valid. Records: "<<count<<endl;
    }
   
    void validateLedgerFile()
    {
    ifstream fin("PointsLedger.txt");
    if(!fin)
    {
        cout<<"PointsLedger.txt cannot be opened!"<<endl;
        return;
    }
    int id, points, count=0;
    string date;
    while(fin>>id)
    {
        fin.ignore();
        if(!getline(fin, date) || !(fin>>points))
        {
            cout<<"Incomplete PointsLedger transaction!"<<endl;
            fin.close();
            return;
        }
        fin.ignore();
        if(id<=0 || date.empty())
        {
            cout<<"Invalid PointsLedger transaction "<<count+1<<endl;
            fin.close();
            return;
        }

        count++;
    }
     fin.close();

       cout<<"PointsLedger.txt is valid. Transactions: "<<count<<endl;
    }

    void validateRedemptionFile()
    {
        ifstream fin("Redemption.txt");
        if(!fin)
        {
            cout << "Redemption.txt cannot be opened!" << endl;
            return;
        }
        int customerID, rewardID, points, count = 0;
        string rewardName, date;
        while(fin >> customerID)
        {
            if(!(fin >> rewardID))
            {
                cout << "Incomplete Redemption record!" << endl;
                fin.close();
                return;
            }
            fin.ignore();
            if(!getline(fin, rewardName) || !(fin >> points))
            {
                cout << "Incomplete Redemption record!" << endl;
                fin.close();
                return;
            }
            fin.ignore();
            if(!getline(fin, date))
            {
                cout << "Incomplete Redemption record!" << endl;
                fin.close();
                return;
            }
            if(customerID <= 0 || rewardID <= 0 || rewardName.empty() ||
               points <= 0 || date.empty())
            {
                cout << "Invalid Redemption record " << count + 1 << endl;
                fin.close();
                return;
            }
            count++;
        }
        fin.close();
        cout << "Redemption.txt is valid. Records: " << count << endl;
    }
    void validateAdjustmentFile()
    {
        ifstream fin("Adjustments.txt");
        if(!fin)
        {
            cout << "Adjustments.txt cannot be opened!" << endl;
            return;
        }
        string type, date, reason;
        int customerID, purchaseID, points, count = 0;
        while(getline(fin, type))
        {
            if(!(fin >> customerID) || !(fin >> purchaseID) || !(fin >> points))
            {
                cout<<"Incomplete Adjustment record!"<<endl;
                fin.close();
                return;
            }
            fin.ignore();
            if(!getline(fin, date) || !getline(fin, reason))
            {
                cout<<"Incomplete Adjustment record!"<<endl;
                fin.close();
                return;
            }
            if((type != "Expiry" && type != "Correction" && type != "Reversal" && type != "Refund") || 
            customerID <= 0 || purchaseID < 0 || points == 0 ||date.empty() || reason.empty())
            {
                cout<<"Invalid Adjustment record "<<count+1<<endl;
                fin.close();
                return;
            }
            count++;
        }
        fin.close();
        cout<<"Adjustments.txt is valid. Records: "<<count<<endl;
    }
    void validateRulesFile()
    {
        ifstream fin("LoyaltyRules.txt");
        if(!fin)
        {
            cout<<"LoyaltyRules.txt cannot be opened!"<<endl;
            return;
        }
        double spending, silver, gold, platinum, redemption;
        int points, expiry;
        if(!(fin>>spending>>points>>silver>>gold>>platinum>>redemption>>expiry))
        {
            cout<<"LoyaltyRules.txt has incomplete data!"<<endl;
            fin.close();
            return;
        }
        fin.close();
        if(spending <= 0 || points <= 0 || silver <= 0 || gold <= 0 || platinum <= 0 || redemption <= 0 || expiry <= 0)
        {
            cout<<"Invalid Loyalty Rules!"<<endl;
            return;
        }
        cout<<"LoyaltyRules.txt is valid."<<endl;
    }
    void validateRewardsFile()
    {
        ifstream fin("Rewards.txt");
        if(!fin)
        {
            cout<<"Rewards.txt cannot be opened!"<<endl;
            return;
        }
        int count, id, points;
        string name;
        if(!(fin >> count) || count < 0 || count > 100)
        {
            cout<<"Invalid Reward count!"<<endl;
            fin.close();
            return;
        }
        for(int i=0; i<count; i++)
        {
            if(!(fin>>id))
            {
                cout<<"Incomplete Reward record!"<<endl;
                fin.close();
                return;
            }
            fin.ignore();
            if(!getline(fin, name) || !(fin>>points))
            {
                cout<<"Incomplete Reward record!"<<endl;
                fin.close();
                return;
            }
            if(id<=0 || name.empty() || points<=0)
            {
                cout<<"Invalid Reward record "<<i+1<<endl;
                fin.close();
                return;
            }
        }
        fin.close();
        cout<<"Rewards.txt is valid. Rewards: "<<count<<endl;
    }
    void validateAllFiles()
    {
        cout<<"--- File Validation ---"<<endl;
        validateCustomerFile();
        validatePurchaseFile();
        validateLedgerFile();
        validateRedemptionFile();
        validateAdjustmentFile();
        validateRulesFile();
        validateRewardsFile();
    }
    void fileValidationMenu()
    {
        int choice;
            cout<<"--- Module 6: File Handling ---"<<endl;
            cout<<"1. Customer File"<<endl;
            cout<<"2. Purchase File"<<endl;
            cout<<"3. Points Ledger"<<endl;
            cout<<"4. Redemption File"<<endl;
            cout<<"5. Adjustments File"<<endl;
            cout<<"6. Loyalty Rules File"<<endl;
            cout<<"7. Rewards File"<<endl;
            cout<<"8. Validate All Files"<<endl;
            cout<<"9. Back"<<endl;
           do{
             cout<<"Enter Choice: ";
            cin>>choice;

            switch(choice)
            {
                case 1: validateCustomerFile(); break;
                case 2: validatePurchaseFile(); break;
                case 3: validateLedgerFile(); break;
                case 4: validateRedemptionFile(); break;
                case 5: validateAdjustmentFile(); break;
                case 6: validateRulesFile(); break;
                case 7: validateRewardsFile(); break;
                case 8: validateAllFiles(); break;
                case 9: break;
                default: 
                  cout<<"Invalid Choice!"<<endl;
            }
        } while(choice != 9);
    }
};

int main()
{
  Customer First;
  LoyaltyRule rule;
  Redemption redeem;
  Purchase Product(rule);
  Reports report;
  FileValidation fileCheck;
  rule.loadRules();
  int choice;
     cout<<"-------------Customer Management------------------         "<<endl;
      cout<<"1. Register Customer"<<endl<<"2. Display Customers"<<endl<<"3. Search Customer"<<endl<<"4. Manage customer details and membership"<<endl;
      cout<<"---------- Reward Rule Configuration --------"<<endl;
      cout<<"5. Set Points Rule"<<endl;cout<<"7. Set Tier Multipliers"<<endl<<"8. Set Redemption Value"<<endl<<"9. Set Expiry Period"<<endl;
      cout<<"10. Add Reward"<<endl<<"11. Display Loyalty Rules"<<endl<<"12. Display Rewards"<<endl<<"13. Save Rules and Rewards"<<endl;
      cout<<"-------------Product Purchase-----------------"<<endl;
      cout<<"14. Record Purchase"<<endl<<"15. Display Purchases"<<endl<<"16. Display Points Ledger"<<endl;
      cout<<"17. Display Rewards"<<endl<<"18. Display Points Balance"<<endl<<"19. Redeem Reward"<<endl<<"20. Points Adjustment"<<endl;
      cout<<"21. Reports"<<endl<<"22.File Validation"<<endl<<"23. Exit"<<endl;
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
          First.manageCustomer();
          break;
        case 5:
          rule.setPointsRule();
          break;
        case 6:
          rule.tierMultiplier();
          break;
        case 7:
          rule.redemptionValues();
          break;
        case 8:
          rule.expiryPoints();
          break;
        case 9:
          rule.reward();
          break;
        case 10:
          rule.displayRules();
          break;
        case 11:
          rule.displayRewards();
          break;
        case 12:
          rule.saveRules();
          break;
        case 13:
          Product.recordPurchase();
          break;
        case 14:
          Product.displayPurchases();
          break;
        case 15:
          Product.displayPointsLedger();
          break; 
        case 16:
          redeem.displayRewards();
          break;
        case 17:
          redeem.displayBalance();
          break;
        case 18:
          redeem.redeemReward();
          break;
        case 19:
          redeem.pointsAdjustment();
          break; 
        case 20:
          report.showReports();
          break;  
        case 21:
          fileCheck.fileValidationMenu();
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