#include <bits/stdc++.h>
using namespace std;
int s,d,ph,cnt;
map<char,string> mp;
string h="001b01c1d1a",r="100010011";
struct Pass{
	string name,key;
};
struct Node{
	int l,r,f,v;
	char c;
};
Pass p[10000];
Node t[10000];
void buildtree(int x){
	 
	if(h[ph]=='0'){
		ph++;
		t[x].v=0;
		cnt++;
		t[x].l=cnt;
		t[cnt].f=x;
		buildtree(cnt);
		cnt++;
		t[x].r=cnt;
		t[cnt].f=x;
		buildtree(cnt);     //  cout<<x<<" "<<t[x].f<<endl;
		return ;
	}
	if(h[ph]=='1'){
		t[x].c=h[ph+1];
		t[x].v=1;
		ph+=2;             // cout<<x<<" "<<t[x].f<<endl;
		return ;		
	}
}
string readtree(string s){
	int x=1,fl=0,i=0;
	string re;
	while(i<s.size()){
		if(fl==0){
			fl=1;x=1;
		}
		if(fl==1){
			if(s[i]=='0'){
				x=t[x].l;
			}
			else if(s[i]=='1'){
				x=t[x].r;
			}
			if(t[x].v==1) re=re+t[x].c,fl=0;
		}
		i++;
	}
	return re;
}
string tred(string h){
	string hr="";
	if(h[0]=='H'){
		int ee[100];
		long long e=0;
		int w=(h[h.size()-2]-'0')*16+(h[h.size()-1]-'0');
//		cout<<w<<" "<<h.size()-w-1<<endl;
		for(int i=1;i<=h.size()-3;i++){
//			cout<<mp[h[i]];
			hr=hr+mp[h[i]];
		}
//		cout<<"hr="<<hr<<endl;
		hr=hr.substr(0,hr.size()-w);
//		cout<<"hr="<<hr<<endl;
	}
	return readtree(hr);
}
int main(){
	cin>>s>>d;
	for(int i=1;i<=s;i++){
		cin>>p[i].name>>p[i].key;
	}
	cin>>h;
{//mp 

	mp['0']="0000";
	mp['1']="0001";
	mp['2']="0010";
	mp['3']="0011";
	mp['4']="0100";
	mp['5']="0101";
	mp['6']="0110";
	mp['7']="0111";
	mp['8']="1000";
	mp['9']="1001";
	mp['a']="1010";
	mp['A']="1010";
	mp['b']="1011";
	mp['B']="1011";
	mp['c']="1100";
	mp['C']="1100";
	mp['d']="1101";
	mp['D']="1101";
	mp['e']="1110";
	mp['E']="1110";
	mp['f']="1111";
	mp['F']="1111";
}
	cnt=1;
	buildtree(cnt);
//	cout<<readtree(r);
	int n,c1,c2;
	string k,v;
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>c1>>c2;;
		if(c1==1){
			cout<<p[c2].name<<": "<<p[c2].key<<endl; 			
		}
		if(c1==3){
			if(c2==0){
				cin>>k>>v;
				if(k[0]=='H'&&k[1]!='H'){
					k=tred(k);
				}
				else if(k[0]=='H'&&k[1]=='H'){
					k=k.substr(1,k.size()-1);
				}
				if(v[0]=='H'&&v[1]!='H'){
					v=tred(v);
				}
				else if(v[0]=='H'&&v[1]=='H'){
					v=v.substr(1,v.size()-1);
			    }
		    }
			else{
				k=p[c2].name;
				cin>>v;
				if(v[0]=='H'&&v[1]!='H'){
					v=tred(v);
				}
				else if(v[0]=='H'&&v[1]=='H'){
					v=v.substr(1,v.size()-1);
				}
				
			}
		cout<<k<<": "<<v<<endl;	 
				
				
		}
		if(c1==2){
			if(c2==0){
				cin>>k>>v;
				if(k[0]=='H'&&k[1]!='H'){
					k=tred(k);
				}
				else if(k[0]=='H'&&k[1]=='H'){
					k=k.substr(1,k.size()-1);
				}
				if(v[0]=='H'&&v[1]!='H'){
					v=tred(v);
				}
				else if(v[0]=='H'&&v[1]=='H'){
					v=v.substr(1,v.size()-1);
			    }
		    }
			else{
				k=p[c2].name;
				cin>>v;
				if(v[0]=='H'&&v[1]!='H'){
					v=tred(v);
				}
				else if(v[0]=='H'&&v[1]=='H'){
					v=v.substr(1,v.size()-1);
				}
				
			}
		    cout<<k<<": "<<v<<endl;	 
		    Pass np;
		    np.name=k;
		    np.key=v;
			for(int i=s+d;i>s+1;i--){
				p[i]=p[i-1];				
			}	
			p[s+1]=np;
//			cout<<s+1<<" "<<p[s+1].name<<":::"<<p[s+1].key<<endl;	
		}
			
	}
	return 0; 
}

















/*	string h="H898007",hr="";
	if(h[0]=='H'){
		int ee[100];
		long long e=0;
		int w=(h[h.size()-2]-'0')*16+(h[h.size()-1]-'0');
//		cout<<w<<" "<<h.size()-w-1<<endl;
		for(int i=1;i<=h.size()-3;i++){
//			cout<<mp[h[i]];
			hr=hr+mp[h[i]];
		}
//		cout<<"hr="<<hr<<endl;
		hr=hr.substr(0,hr.size()-w);
//		cout<<"hr="<<hr<<endl;
	}
	
*/	


