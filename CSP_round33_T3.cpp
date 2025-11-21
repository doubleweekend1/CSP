#include <bits/stdc++.h>
using namespace std;
map<string,int> mp,p;
int sx=0;
int gcd(int x,int y){
	if(x==0) return y;
	return gcd(y%x,x);
}
struct matix{
	int r,c;
	int a[100][100];//have c ge unknown x ,,,,rank-c>0   ------>Y
	void clear(){
		r=c=0;
		for(int i=0;i<=99;i++){
			for(int j=0;j<=99;j++){
				a[i][j]=0;
			} 
		}
	}
	void print(){
		for(int i=0;i<r;i++){
			for(int j=0;j<c;j++){
				cout<<setw(3)<<a[i][j]<<" ";
			} 
			cout<<endl;
		}
	}
	void rowmulti(int x,int k){
		for(int i=0;i<c;i++){
			a[x][i]*=k;
		}
	}
	void rowdivid(int x){
		int g=a[x][0];
		for(int i=1;i<c;i++){
			g=gcd(g,a[x][i]);
		}
		if(g==1) return ;
		for(int i=0;i<c;i++){
			a[x][i]/=g;
		}
	}
	void rowadd(int x,int k,int xx){
		for(int i=0;i<c;i++){
			a[x][i]+=a[xx][i]*k;
		}
	}
	void rowchange(int x,int  xx){
		int t;
		for(int i=0;i<c;i++){
			t=a[x][i];
			a[x][i]=a[xx][i];
			a[xx][i]=t;
		}
	}
	void elim(int x,int y){//��a[x][y]�Ѵ���x�еĵ�y����Ϊ0 
		for(int i=x+1;i<r;i++){
			if(a[i][y]==0) continue;
			int g=gcd(abs(a[x][y]),abs(a[i][y]));
			int k=a[x][y]/g;
			rowmulti(i,k);
//			cout<<"aftermulti"<<" g="<<g<<" i="<<i<<" x="<<x<<a[x][y]<<" "<<a[i][y]<<endl;
//			print();
			k=a[i][y]/a[x][y];
			rowadd(i,-k,x);
		}
	}
    int  standardize(){
    	int pivot=0;
    	for(int i=0,j=0;i<r&&j<c;i++,j++){
//    		cout<<endl;
//			print();
    		if(a[i][j]==0){
    			int t;
    			for(t=i+1;t<r;t++){
    				if(a[t][j]!=0){
    					rowchange(i,t);
    					break;
					}
				}
				if(t==r){	
				    --i;				
					continue;
				}
								
	    	}
	    	++pivot;
	    	elim(i,j);
		}
		return pivot;
	}	
};
matix fun; 
void deal(string s,int c){
	s=s+'a';
	mp.clear();
	int l=s.size();
	int flag=0; 
	string w="",d="";
	int num;
	for(int i=0;i<l;i++){
		if('a'<=s[i]&&s[i]<='z'){
			if(flag==0){
				w=w+s[i];
			}
			if(flag==1){//����w��Ӧ��p[w]�� 
				sscanf(d.c_str(),"%d",&num);
				//num=stoi(d)
				if(p.find(w)==p.end()){
					p[w]=sx;
					++sx;
					fun.r++;
				}
				fun.a[p[w]][c]=num;
				w="";
				w=w+s[i];
				d="";
				flag=0;
			}			
		}
		else {
			d=d+s[i];
			flag=1;
		}
	}
	
}
void func(){
	fun.clear();
	sx=0;
	p.clear();
	int m;
	cin>>m;
	string s[100];
	fun.c=m;
	for(int i=0;i<m;i++){
		cin>>s[i];
		deal(s[i],i);
	}
//	fun.print();
//	cout<<fun.standardize()<<endl;
//	fun.print();
    if(fun.standardize()<fun.c) cout<<"Y"<<endl;
    else cout<<"N"<<endl;
}
int main(){
	int n;
	cin>>n;
	while(n--){
		func();
	}
	return 0;
}

