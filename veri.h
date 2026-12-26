#include <string>
#include <map>
#include <vector>
#include <cstdlib>
#include <cstdio>
#include <cstring>
struct J{char t=0;std::string s;double n=0;std::map<std::string,J> o;std::vector<J> a;};
struct Oku{const char*p;bool ok=true;int d=0;
 void b(){while(*p==' '||*p=='\n'||*p=='\r'||*p=='\t')p++;}
 bool y(char c){b();if(*p!=c)return false;p++;return true;}
 int hx(){int v=0;for(int i=0;i<4;i++){char c=*p;int h=c>='0'&&c<='9'?c-'0':(c|32)>='a'&&(c|32)<='f'?(c|32)-'a'+10:-1;if(h<0){ok=false;return 0;}v=v*16+h;p++;}return v;}
 std::string str(){std::string r;if(!y('"')){ok=false;return r;}
  while(*p&&*p!='"'){if(*p!='\\'){r+=*p++;continue;}p++;char c=*p;if(!c)break;p++;
   if(c=='u'){unsigned u=hx();if(u>=0xD800&&u<0xDC00&&p[0]=='\\'&&p[1]=='u'){p+=2;u=0x10000+((u-0xD800)<<10)+(hx()-0xDC00);}
    if(u<128)r+=char(u);else if(u<2048){r+=char(192|u>>6);r+=char(128|(u&63));}
    else if(u<65536){r+=char(224|u>>12);r+=char(128|(u>>6&63));r+=char(128|(u&63));}
    else{r+=char(240|u>>18);r+=char(128|(u>>12&63));r+=char(128|(u>>6&63));r+=char(128|(u&63));}}
   else r+=c=='n'||c=='r'||c=='t'?' ':c;}
  if(*p=='"')p++;else ok=false;return r;}
 J val(){J j;b();if(++d>40){ok=false;return j;}
  if(*p=='{'){p++;j.t='o';if(!y('}')){do{std::string k=str();if(!y(':'))ok=false;if(!ok)break;j.o[k]=val();}while(ok&&y(','));if(!y('}'))ok=false;}}
  else if(*p=='['){p++;j.t='a';if(!y(']')){do j.a.push_back(val());while(ok&&y(','));if(!y(']'))ok=false;}}
  else if(*p=='"'){j.t='s';j.s=str();}
  else if(!strncmp(p,"true",4)||!strncmp(p,"null",4))p+=4;else if(!strncmp(p,"false",5))p+=5;
  else{char*e;j.n=strtod(p,&e);if(e==p)ok=false;p=e;j.t='n';}
  d--;return j;}};
static bool coz(const std::string&m,J&j){Oku o{m.c_str()};j=o.val();o.b();return o.ok&&!*o.p&&j.t=='o';}
static std::string kanon(const std::string&k){if(k.empty())return k;size_t i=0;while(i+1<k.size()&&k[i]=='0')i++;return k.substr(i);}
struct Urun{std::string ad;long long f;};
static std::string tirnak(const std::string&s){std::string r="\"";for(unsigned char c:s){if(c=='"'||c=='\\')r+='\\';if(c>=32)r+=c;}return r+'"';}
static std::string para(long long k){char b[32];snprintf(b,32,"%lld.%02lld",k/100,k%100);return b;}
static long long kurus(double d){return d>0&&d<1e9?(long long)(d*100+.5):0;}
static void urunEkle(std::map<std::string,Urun>&u,const J&j){for(auto&x:j.o){auto&a=x.second.a;if(a.size()>1&&a[0].t=='s'&&kurus(a[1].n))u[kanon(x.first)]={a[0].s,kurus(a[1].n)};}}
static std::string urunMetni(const std::map<std::string,Urun>&u){std::string r="{";for(auto&x:u){if(r.size()>1)r+=',';r+=tirnak(x.first)+":["+tirnak(x.second.ad)+","+para(x.second.f)+"]";}return r+"}";}
static std::string sayiMetni(const std::map<std::string,long long>&m,bool tl){std::string r="{";for(auto&x:m){if(r.size()>1)r+=',';r+=tirnak(x.first)+":"+(tl?para(x.second):std::to_string(x.second));}return r+"}";}
