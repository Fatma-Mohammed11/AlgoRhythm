#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fast ios::sync_with_stdio(false); cin.tie(NULL);

bool isValid(int hours, int minutes, int seconds) {
    return ((hours>=0) &&(minutes>=0 && minutes<=59)&& (seconds>=0 && seconds<=59) ) ;
}

struct Song {
    int songId;
    string songName;
    string artistName;
    Song* left;
    Song* right;
    int songDuration;
    Song (int songId , string songName, string artistName , int songDuration) {
        this->songId = songId;
        this->songName = songName;
        this->artistName = artistName;
        this->songDuration = songDuration;
        left = nullptr;
        right = nullptr;
    }
};

signed main() {
    fast

    int Id ,SDHours, SDMinutes , SDSeconds ;cin>>Id>>SDHours>>SDMinutes>>SDSeconds ;
    string Sname,Aname;
    cin.ignore();
    getline(cin,Sname),getline(cin,Aname);
    int sd=0;
    if (!isValid(SDHours,SDMinutes,SDSeconds)) {
        cout<<"Invalid Duration"<<endl;
        return 0;
    }
    else  {
        sd+=((SDHours*3600)+(SDMinutes*60)+SDSeconds);
        if (sd<=0) {
            cout<<"Invalid Duration"<<endl;
            return 0;
        }
    }
    Song* root = new Song(Id,Sname,Aname,sd);
    delete root;
    return 0;
}
