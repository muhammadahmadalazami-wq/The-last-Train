#include "util.h"
#include "config.h"
#include <iostream>
using namespace std;

int clampInt(int val,int minVal,int maxVal)
{
if(val<minVal)
{
return minVal;
}
if(val>maxVal)
{
return maxVal;
}
return val;
}

bool isSpaceChar(char c)
{
return c==' '||c=='\t'||c=='\r'||c=='\n';
}

void trimWhitespace(char* str)
{
if(str==nullptr){
return;
}
int start=0;
while(str[start]!='\0'&&isSpaceChar(str[start]))
{
start++;
}
int end=start;
while(str[end]!='\0')
{
end++;
}
end--;
while(end>=start&&isSpaceChar(str[end]))
{
end--;
}
int j=0;
for(int i=start;i<=end;i++)
{
str[j]=str[i];
j++;
}
str[j]='\0';
}

bool stringEquals(const char* a,const char* b)
{
if(a==nullptr||b==nullptr)
{
return false;
}
int i=0;
while(a[i]!='\0'&&b[i]!='\0')
{
if(a[i]!=b[i])
{
return false;
}
i++;
}
return a[i]==b[i];
}
void printHeader(const char* title)
{
cout<<"=================================================="<<endl;
cout<<" "<<title<<endl;
cout<<"=================================================="<<endl;
}

void clearScreen()
{
for(int i=0;i<2;i++)
{
cout<<endl;
}
}

bool isBlankLine(const char* str)
{
if(str==nullptr)
{
return true;
}
for(int i=0;str[i]!='\0';i++)
{
if(!isSpaceChar(str[i]))
{
return false;
}
}
return true;
}

bool splitKeyValue(const char* line,char key[],int keySize,char value[],int valueSize)
{
int i=0;
int k=0;
while(line[i]!='\0'&&line[i]!=':')
{
if(k<keySize-1)
{
key[k]=line[i];
k++;
}
i++;
}
key[k]='\0';
if(line[i]!=':')
{
value[0]='\0';
return false;
}
i++;
int v=0;
while(line[i]!='\0')
{
if(v<valueSize-1)
{
value[v]=line[i];
v++;
}
i++;
}
value[v]='\0';
trimWhitespace(key);
trimWhitespace(value);
return true;
}

bool parseRoomLabel(const char* text,int& floor,int& room)
{
if(text==nullptr){
return false;
}
if(text[0]!='F'||text[1]<'0'||text[1]>'9'||text[2]!='-'||text[3]!='R'||text[4]<'0'||text[4]>'9'||text[5]!='\0')
{
return false;
}
int f=text[1]-'0';
int r=text[4]-'0';
if(f<1||f>NUM_FLOORS||r<1||r>ROOMS_PER_FLOOR)
{
return false;
}
floor=f;
room=r;
return true;
}

bool readIntInput(int& value)
{
int temp=0;
if(cin>>temp)
{
value=temp;
return true;
}
if(!cin.eof())
{
cin.clear();
cin.ignore(1000,'\n');
}
return false;
}
