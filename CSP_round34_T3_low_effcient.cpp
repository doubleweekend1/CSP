#include <bits/stdc++.h>
using namespace std;
#define DEBUG
int n,m,t; 
string table[10001];
struct Cut{
	string a1,a2;
	int times;
	bool operator<(const Cut& b)const{
		if(a1<b.a1) return 1;
		if(a1>b.a1) return 0;
		if(a2<b.a2) return 1;
		//if(a2>b.a2) return 0;
		return 0;		
	} 	
};
struct Word{
	vector<string> s;
	int f;
};
int cmp(Cut ca,Cut cb){
	if(ca.times>cb.times) return 1;
	if(ca.times<cb.times) return 0;
	string a=ca.a1+ca.a2,b=cb.a1+cb.a2;
	if(a.size()<b.size()) return 1;
	if(a.size()>b.size()) return 0;
	if(ca.a1.size()<cb.a1.size()) return 1;
	if(ca.a1.size()>cb.a1.size()) return 0;
	if(a<=b) return 1;
	return 0; 
}
Word word[10001];
Cut cut[1000006];
int smerge(){
	map<Cut,int> mp;
	int cnt=1,fg=1;
	for(int i=1;i<=n;i++){
		for(int j=0;j<word[i].s.size()-1;j++){
			fg=0;
			string s1=word[i].s[j],s2=word[i].s[j+1];
			Cut temp={s1,s2,0};
			if(mp[temp]==0){
				mp[temp]=cnt;
				cut[cnt]={s1,s2,word[i].f};
				cnt++;
			}
			else{
				cut[mp[temp]].times+=word[i].f;
			}
		}
	}
	if(fg) return -1;
	int mx=1;
	for(int i=2;i<cnt;i++){
		if(cmp(cut[i],cut[mx])){
			mx=i;
		}
	}
	string l=cut[mx].a1,r=cut[mx].a2;
	for(int i=1;i<=n;i++){
		int index=0,flag=0;
		for(int j=0;j<word[i].s.size();j++){
			if(word[i].s[j]==l&&word[i].s[j+1]==r){
//				flag=1;
				word[i].s[index++]=l+r;
				j++;
			}
			else{
//				if(flag) 
				    word[i].s[index++]=word[i].s[j];
			}
		}
		word[i].s.resize(index);
	}
	table[++t]=l+r;
#ifdef DEBUG
	cout<<"l="<<l<<" r="<<r<<" t="<<t<<endl;
	for(int i=1;i<=n;i++){
		int index=0,flag=0;
		for(int j=0;j<word[i].s.size();j++){
			cout<<word[i].s[j]<<' ';
		}
		cout<<endl;
	}
#endif	
	return 1;
} 
int main(){
	cin>>n>>m;
	char c;string s;
	for(int i=1;i<=n;i++){
		cin>>s>>word[i].f;
		for(int j=0;j<s.size();j++){//table[1,2...]
			word[i].s.push_back(string(1, s[j]));
			if(find(table+1,table+t+1,string(1,s[j]))==table+t+1){
				table[++t]=s[j];
			} 
		}
	}
	sort(table+1,table+t+1);
	while(t<m){
		smerge();
	}	
	for(int i=1;i<=t;i++){
		cout<<table[i]<<endl;
	}
	return 0;
}

