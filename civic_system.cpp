#include <iostream>
#include <string>
#include <iomanip>
#include <cstring>
using namespace std;

const int MAX_CITIZENS=100,MAX_COMPLAINTS=200,MAX_TEAMS=20;

class Citizen{
    int citizenID;
    string name,phone,address;
public:
    Citizen(){citizenID=0;name="Unknown";phone="Not Available";address="Not Available";}
    Citizen(int id,string n,string p,string a){citizenID=id;name=n;phone=p;address=a;}
    Citizen(const Citizen &c){citizenID=c.citizenID;name=c.name;phone=c.phone;address=c.address;}
    ~Citizen(){}
    int getID()const{return citizenID;}
    string getName()const{return name;}
    void display()const{
        cout<<"\nCitizen ID : "<<citizenID<<"\nName       : "<<name
            <<"\nPhone      : "<<phone<<"\nAddress    : "<<address<<endl;
    }
};

class Workload{
    int currentWork,capacity;
public:
    Workload(int work=0,int cap=0){currentWork=work;capacity=cap;}
    Workload operator+(const Workload &w){
        return Workload(currentWork+w.currentWork,capacity+w.capacity);
    }
    void display()const{cout<<currentWork<<"/"<<capacity;}
};

class ResponseTeam{
protected:
    int teamID,capacity,workload;
    string teamName;
    static int totalTeams;
public:
    ResponseTeam(){teamID=0;teamName="Unknown";capacity=0;workload=0;totalTeams++;}
    ResponseTeam(int id,string name,int cap){
        teamID=id;teamName=name;capacity=cap;workload=0;totalTeams++;
    }
    virtual ~ResponseTeam(){totalTeams--;}
    virtual void handleComplaint(string type)=0;
    virtual string getTeamType()=0;
    int getTeamID()const{return teamID;}
    string getTeamName()const{return teamName;}
    int getWorkload()const{return workload;}
    int getCapacity()const{return capacity;}
    bool hasCapacity(){return workload<capacity;}
    void increaseWorkload(){if(workload<capacity)workload++;}
    void decreaseWorkload(){if(workload>0)workload--;}
    void displayTeam(){
        cout<<left<<setw(10)<<teamID<<setw(25)<<teamName
            <<setw(20)<<getTeamType()<<setw(12)<<workload
            <<setw(12)<<capacity<<endl;
    }
    static int getTotalTeams(){return totalTeams;}
    bool operator>(const ResponseTeam &t){return workload>t.workload;}
};
int ResponseTeam::totalTeams=0;

class MunicipalDepartment:virtual public ResponseTeam{
protected:
    string department;
public:
    MunicipalDepartment(){department="General";}
    MunicipalDepartment(string dept){department=dept;}
    virtual ~MunicipalDepartment(){}
};

class EmergencySupport:virtual public ResponseTeam{
protected:
    bool emergencyReady;
public:
    EmergencySupport(){emergencyReady=true;}
    virtual ~EmergencySupport(){}
    void emergencyMode(){emergencyReady=true;}
};

class SanitationTeam:public MunicipalDepartment{
public:
    SanitationTeam(int id,int cap):ResponseTeam(id,"Sanitation Team",cap),MunicipalDepartment("Sanitation"){}
    void handleComplaint(string type)override{cout<<"Sanitation Team is handling: "<<type<<endl;}
    string getTeamType()override{return "Sanitation";}
};

class RoadTeam:public MunicipalDepartment{
public:
    RoadTeam(int id,int cap):ResponseTeam(id,"Road Maintenance Team",cap),MunicipalDepartment("Road Maintenance"){}
    void handleComplaint(string type)override{cout<<"Road Maintenance Team is handling: "<<type<<endl;}
    string getTeamType()override{return "Road Maintenance";}
};

class ElectricalTeam:public MunicipalDepartment{
public:
    ElectricalTeam(int id,int cap):ResponseTeam(id,"Electrical Team",cap),MunicipalDepartment("Electrical"){}
    void handleComplaint(string type)override{cout<<"Electrical Team is handling: "<<type<<endl;}
    string getTeamType()override{return "Electrical";}
};

class WaterTeam:public MunicipalDepartment{
public:
    WaterTeam(int id,int cap):ResponseTeam(id,"Water Supply Team",cap),MunicipalDepartment("Water"){}
    void handleComplaint(string type)override{cout<<"Water Supply Team is handling: "<<type<<endl;}
    string getTeamType()override{return "Water";}
};

class PublicSafetyTeam:public EmergencySupport{
public:
    PublicSafetyTeam(int id,int cap):ResponseTeam(id,"Public Safety Team",cap){}
    void handleComplaint(string type)override{cout<<"Public Safety Team is handling: "<<type<<endl;}
    string getTeamType()override{return "Public Safety";}
};

class Complaint{
    int complaintID,citizenID,priorityScore,assignedTeamID;
    string type,description,location,urgency,status;
    char *remarks;
public:
    static int totalComplaints,activeComplaints;

    Complaint(){
        complaintID=0;citizenID=0;type="Unknown";description="";location="";
        urgency="Low";status="Pending";priorityScore=0;assignedTeamID=0;
        remarks=new char[100];strcpy(remarks,"No remarks");
    }

    Complaint(int cid,int citizen,string t,string d,string loc,string urg){
        complaintID=cid;citizenID=citizen;type=t;description=d;location=loc;
        urgency=urg;status="Pending";assignedTeamID=0;
        remarks=new char[100];strcpy(remarks,"Complaint registered");
        calculatePriority();totalComplaints++;activeComplaints++;
    }

    Complaint(const Complaint &c){
        complaintID=c.complaintID;citizenID=c.citizenID;type=c.type;
        description=c.description;location=c.location;urgency=c.urgency;
        status=c.status;priorityScore=c.priorityScore;
        assignedTeamID=c.assignedTeamID;remarks=new char[100];
        strcpy(remarks,c.remarks);
    }

    ~Complaint(){delete[] remarks;}

    void calculatePriority(){
        priorityScore=0;
        if(type=="Pothole")priorityScore+=30;
        else if(type=="Streetlight")priorityScore+=25;
        else if(type=="Garbage")priorityScore+=20;
        else if(type=="Water Leakage")priorityScore+=35;
        else if(type=="Unsafe Public Space")priorityScore+=40;
        else priorityScore+=15;

        if(urgency=="Critical")priorityScore+=50;
        else if(urgency=="High")priorityScore+=35;
        else if(urgency=="Medium")priorityScore+=20;
        else priorityScore+=10;
    }

    bool operator>(const Complaint &c)const{return priorityScore>c.priorityScore;}
    int getID()const{return complaintID;}
    int getCitizenID()const{return citizenID;}
    string getType()const{return type;}
    string getStatus()const{return status;}
    int getPriority()const{return priorityScore;}
    int getTeamID()const{return assignedTeamID;}
    void assignTeam(int id){assignedTeamID=id;}

    void updateStatus(string newStatus){
        if(status!="Resolved"&&newStatus=="Resolved"){
            activeComplaints--;
            if(remarks!=nullptr)strcpy(remarks,"Complaint resolved");
        }
        status=newStatus;
    }

    void display()const{
        cout<<"\n------------------------------------------"
            <<"\nComplaint ID   : "<<complaintID
            <<"\nCitizen ID     : "<<citizenID
            <<"\nType           : "<<type
            <<"\nDescription    : "<<description
            <<"\nLocation       : "<<location
            <<"\nUrgency        : "<<urgency
            <<"\nPriority Score : "<<priorityScore
            <<"\nStatus         : "<<status
            <<"\nAssigned Team  : "<<assignedTeamID
            <<"\nRemarks        : "<<remarks
            <<"\n------------------------------------------\n";
    }
};

int Complaint::totalComplaints=0;
int Complaint::activeComplaints=0;

class CivicComplaintSystem{
    Citizen citizens[MAX_CITIZENS];
    Complaint complaints[MAX_COMPLAINTS];
    ResponseTeam *teams[MAX_TEAMS];
    int citizenCount,complaintCount,teamCount,nextCitizenID,nextComplaintID;

public:
    CivicComplaintSystem(){
        citizenCount=0;complaintCount=0;teamCount=0;
        nextCitizenID=1001;nextComplaintID=5001;
        teams[teamCount++]=new SanitationTeam(101,5);
        teams[teamCount++]=new RoadTeam(102,5);
        teams[teamCount++]=new ElectricalTeam(103,5);
        teams[teamCount++]=new WaterTeam(104,5);
        teams[teamCount++]=new PublicSafetyTeam(105,5);
    }

    ~CivicComplaintSystem(){
        for(int i=0;i<teamCount;i++)delete teams[i];
    }

    void registerCitizen(){
        if(citizenCount>=MAX_CITIZENS){cout<<"\nCitizen storage is full.\n";return;}
        string name,phone,address;cin.ignore();
        cout<<"\nEnter citizen name: ";getline(cin,name);
        cout<<"Enter phone number: ";getline(cin,phone);
        cout<<"Enter address: ";getline(cin,address);
        citizens[citizenCount]=Citizen(nextCitizenID,name,phone,address);
        cout<<"\nCitizen registered successfully!\nCitizen ID: "<<nextCitizenID<<endl;
        citizenCount++;nextCitizenID++;
    }

    void displayCitizens(){
        if(citizenCount==0){cout<<"\nNo citizens registered.\n";return;}
        cout<<"\n========== REGISTERED CITIZENS ==========\n";
        for(int i=0;i<citizenCount;i++)citizens[i].display();
    }

    bool citizenExists(int id){
        for(int i=0;i<citizenCount;i++)if(citizens[i].getID()==id)return true;
        return false;
    }

    void registerComplaint(){
        if(complaintCount>=MAX_COMPLAINTS){cout<<"\nComplaint storage is full.\n";return;}
        if(citizenCount==0){cout<<"\nPlease register a citizen first.\n";return;}

        int citizenID,choice,urgencyChoice;
        string type,description,location,urgency;

        cout<<"\nEnter Citizen ID: ";cin>>citizenID;
        if(!citizenExists(citizenID)){cout<<"\nCitizen ID not found.\n";return;}

        cout<<"\n========== COMPLAINT TYPE ==========\n";
        cout<<"1. Pothole\n2. Streetlight Failure\n3. Garbage Accumulation\n";
        cout<<"4. Water Leakage\n5. Unsafe Public Space\n6. Other Civic Issue\n";
        cout<<"Enter choice: ";cin>>choice;

        switch(choice){
            case 1:type="Pothole";break;
            case 2:type="Streetlight";break;
            case 3:type="Garbage";break;
            case 4:type="Water Leakage";break;
            case 5:type="Unsafe Public Space";break;
            case 6:type="Other";break;
            default:cout<<"\nInvalid complaint type.\n";return;
        }

        cin.ignore();
        cout<<"\nEnter complaint description: ";getline(cin,description);
        cout<<"Enter location: ";getline(cin,location);

        cout<<"\n========== URGENCY ==========\n";
        cout<<"1. Low\n2. Medium\n3. High\n4. Critical\n";
        cout<<"Enter urgency: ";cin>>urgencyChoice;

        switch(urgencyChoice){
            case 1:urgency="Low";break;
            case 2:urgency="Medium";break;
            case 3:urgency="High";break;
            case 4:urgency="Critical";break;
            default:cout<<"\nInvalid urgency.\n";return;
        }

        complaints[complaintCount]=Complaint(nextComplaintID,citizenID,type,description,location,urgency);
        cout<<"\nComplaint registered successfully!";
        cout<<"\nComplaint ID: "<<nextComplaintID;
        cout<<"\nPriority Score: "<<complaints[complaintCount].getPriority()<<endl;
        complaintCount++;nextComplaintID++;
    }

    void assignComplaint(){
        int id;cout<<"\nEnter Complaint ID: ";cin>>id;

        for(int i=0;i<complaintCount;i++){
            if(complaints[i].getID()==id){
                string type=complaints[i].getType();int selectedTeam=-1;

                for(int j=0;j<teamCount;j++){
                    string teamType=teams[j]->getTeamType();
                    bool suitable=false;

                    if(type=="Pothole"&&teamType=="Road Maintenance")suitable=true;
                    else if(type=="Streetlight"&&teamType=="Electrical")suitable=true;
                    else if(type=="Garbage"&&teamType=="Sanitation")suitable=true;
                    else if(type=="Water Leakage"&&teamType=="Water")suitable=true;
                    else if(type=="Unsafe Public Space"&&teamType=="Public Safety")suitable=true;
                    else if(type=="Other")suitable=true;

                    if(suitable&&teams[j]->hasCapacity()){selectedTeam=j;break;}
                }

                if(selectedTeam==-1){cout<<"\nNo suitable team available.\n";return;}

                complaints[i].assignTeam(teams[selectedTeam]->getTeamID());
                teams[selectedTeam]->increaseWorkload();
                teams[selectedTeam]->handleComplaint(type);

                cout<<"\nComplaint assigned successfully.";
                cout<<"\nTeam: "<<teams[selectedTeam]->getTeamName()<<endl;
                return;
            }
        }
        cout<<"\nComplaint not found.\n";
    }

    void updateComplaintStatus(){
        int id,choice;cout<<"\nEnter Complaint ID: ";cin>>id;

        for(int i=0;i<complaintCount;i++){
            if(complaints[i].getID()==id){
                cout<<"\n========== STATUS ==========\n1. Pending\n2. In Progress\n3. Resolved\n";
                cout<<"Enter choice: ";cin>>choice;
                string status;

                switch(choice){
                    case 1:status="Pending";break;
                    case 2:status="In Progress";break;
                    case 3:status="Resolved";break;
                    default:cout<<"\nInvalid choice.\n";return;
                }

                if(status=="Resolved"&&complaints[i].getStatus()!="Resolved"){
                    int teamID=complaints[i].getTeamID();
                    for(int j=0;j<teamCount;j++){
                        if(teams[j]->getTeamID()==teamID){
                            teams[j]->decreaseWorkload();break;
                        }
                    }
                }

                complaints[i].updateStatus(status);
                cout<<"\nComplaint status updated successfully.\n";
                return;
            }
        }
        cout<<"\nComplaint not found.\n";
    }

    void displayComplaints(){
        if(complaintCount==0){cout<<"\nNo complaints registered.\n";return;}
        cout<<"\n========== ALL COMPLAINTS ==========\n";
        for(int i=0;i<complaintCount;i++)complaints[i].display();
    }

    void displayHighPriority(){
        if(complaintCount==0){cout<<"\nNo complaints available.\n";return;}
        cout<<"\n========== HIGH PRIORITY COMPLAINTS ==========\n";
        for(int i=0;i<complaintCount;i++)
            if(complaints[i].getPriority()>=70)complaints[i].display();
    }

    void compareComplaints(){
        int id1,id2;cout<<"\nEnter first Complaint ID: ";cin>>id1;
        cout<<"Enter second Complaint ID: ";cin>>id2;

        Complaint *c1=nullptr,*c2=nullptr;

        for(int i=0;i<complaintCount;i++){
            if(complaints[i].getID()==id1)c1=&complaints[i];
            if(complaints[i].getID()==id2)c2=&complaints[i];
        }

        if(c1==nullptr||c2==nullptr){cout<<"\nInvalid complaint ID.\n";return;}

        cout<<"\nComplaint "<<id1<<" Priority: "<<c1->getPriority();
        cout<<"\nComplaint "<<id2<<" Priority: "<<c2->getPriority();

        if(*c1>*c2)cout<<"\n\nComplaint "<<id1<<" has higher priority.\n";
        else if(*c2>*c1)cout<<"\n\nComplaint "<<id2<<" has higher priority.\n";
        else cout<<"\n\nBoth complaints have equal priority.\n";
    }

    void displayTeams(){
        cout<<"\n================ RESPONSE TEAMS ================\n";
        cout<<left<<setw(10)<<"ID"<<setw(25)<<"Team Name"
            <<setw(20)<<"Type"<<setw(12)<<"Workload"<<setw(12)<<"Capacity"<<endl;
        cout<<"------------------------------------------------------------\n";
        for(int i=0;i<teamCount;i++)teams[i]->displayTeam();
    }

    void workloadSummary(){
        cout<<"\n========== TEAM WORKLOAD SUMMARY ==========\n";
        int totalWork=0,totalCapacity=0;

        for(int i=0;i<teamCount;i++){
            cout<<"\n"<<teams[i]->getTeamName()<<" : "
                <<teams[i]->getWorkload()<<"/"<<teams[i]->getCapacity();
            totalWork+=teams[i]->getWorkload();
            totalCapacity+=teams[i]->getCapacity();
        }

        cout<<"\n\nCombined Workload: "<<totalWork;
        cout<<"\nCombined Capacity: "<<totalCapacity;

        Workload w1(totalWork,totalCapacity),w2(0,0);
        Workload combined=w1+w2;

        cout<<"\nCombined Workload/Capacity using operator +: ";
        combined.display();cout<<endl;
    }

    void generateReport(){
        int pending=0,inProgress=0,resolved=0;

        for(int i=0;i<complaintCount;i++){
            if(complaints[i].getStatus()=="Pending")pending++;
            else if(complaints[i].getStatus()=="In Progress")inProgress++;
            else if(complaints[i].getStatus()=="Resolved")resolved++;
        }

        cout<<"\n\n====================================================";
        cout<<"\n          CIVIC RESPONSE REPORT";
        cout<<"\n====================================================";
        cout<<"\n\nTotal Citizens       : "<<citizenCount;
        cout<<"\nTotal Complaints     : "<<Complaint::totalComplaints;
        cout<<"\nActive Complaints    : "<<Complaint::activeComplaints;
        cout<<"\nResolved Complaints  : "<<resolved;
        cout<<"\nPending Complaints   : "<<pending;
        cout<<"\nIn Progress          : "<<inProgress;
        cout<<"\nAvailable Teams      : "<<ResponseTeam::getTotalTeams();

        cout<<"\n\n====================================================";
        cout<<"\n                 TEAM STATUS";
        cout<<"\n====================================================";

        for(int i=0;i<teamCount;i++)
            cout<<"\n"<<teams[i]->getTeamName()<<" -> "
                <<teams[i]->getWorkload()<<"/"<<teams[i]->getCapacity();

        cout<<"\n====================================================\n";
    }

    void menu(){
        int choice;
        do{
            cout<<"\n\n====================================================\n";
            cout<<"     SMART CIVIC COMPLAINT & PUBLIC SAFETY SYSTEM\n";
            cout<<"====================================================\n";
            cout<<"1.  Register Citizen\n";
            cout<<"2.  Display Citizens\n";
            cout<<"3.  Register Complaint\n";
            cout<<"4.  Display All Complaints\n";
            cout<<"5.  Classify & Calculate Priority\n";
            cout<<"6.  Assign Complaint to Team\n";
            cout<<"7.  Update Complaint Status\n";
            cout<<"8.  Display Response Teams\n";
            cout<<"9.  Display Team Workload\n";
            cout<<"10. Display High Priority Complaints\n";
            cout<<"11. Compare Two Complaints\n";
            cout<<"12. Generate Civic Response Report\n";
            cout<<"0.  Exit\n";
            cout<<"====================================================\n";
            cout<<"Enter your choice: ";cin>>choice;

            switch(choice){
                case 1:registerCitizen();break;
                case 2:displayCitizens();break;
                case 3:registerComplaint();break;
                case 4:displayComplaints();break;
                case 5:
                    if(complaintCount==0)cout<<"\nNo complaints available.\n";
                    else{cout<<"\nPriority scores are calculated during registration.\n";displayComplaints();}
                    break;
                case 6:assignComplaint();break;
                case 7:updateComplaintStatus();break;
                case 8:displayTeams();break;
                case 9:workloadSummary();break;
                case 10:displayHighPriority();break;
                case 11:compareComplaints();break;
                case 12:generateReport();break;
                case 0:cout<<"\nThank you for using the Smart Civic Response System.\n";break;
                default:cout<<"\nInvalid choice. Please try again.\n";
            }
        }while(choice!=0);
    }

    void run(){menu();}
};

int main(){
    CivicComplaintSystem system;
    system.run();
    return 0;
}