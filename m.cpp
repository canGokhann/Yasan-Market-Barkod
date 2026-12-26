
#ifndef _UNICODE
#define _UNICODE
#endif
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <winhttp.h>
#include <cwctype>
#include "veri.h"
using std::string;using std::wstring;
static wstring W(const string&s){int n=MultiByteToWideChar(65001,0,s.data(),s.size(),0,0);wstring r(n,0);MultiByteToWideChar(65001,0,s.data(),s.size(),&r[0],n);return r;}
static string U(const wstring&s){int n=WideCharToMultiByte(65001,0,s.data(),s.size(),0,0,0,0);string r(n,0);WideCharToMultiByte(65001,0,s.data(),s.size(),&r[0],n,0,0);return r;}
static std::map<string,Urun> urun;static std::map<string,long long> sepet,satis;
static wstring klasor;static bool bozukU,bozukS,bozukP;
static HWND ana;static HFONT yazi,buyuk;static HBITMAP logo;static int dpi=96,sekme=0;static string bilinmeyen;
enum{TKASA=10,TPANEL,BARKOD,EKLE,YENI,SEPET,ARTI,EKSI,TOPLAM,ALINAN,USTU,NAKIT,KART,BOSALT,CIRO,DURUM,LOGO,ARA,LISTE,PB,PA,PF,KAYDET,SIL,YEDEK,YUKLE,YER,L1,L2,L3,L4,L5};
static HWND C(int id){return GetDlgItem(ana,id);}
static wstring al(int id){int n=GetWindowTextLengthW(C(id));wstring s(n+1,0);GetWindowTextW(C(id),&s[0],n+1);s.resize(n);size_t a=s.find_first_not_of(L" \t"),b=s.find_last_not_of(L" \t");return a==wstring::npos?L"":s.substr(a,b-a+1);}
static void koy(int id,const wstring&s){SetWindowTextW(C(id),s.c_str());}
static void msg(const wstring&s){koy(DURUM,s);}
static wstring TL(long long k){wstring s=W(para(k));s[s.size()-3]=',';return s+L" ₺";}
static long long fiyat(wstring s){for(auto&c:s)if(c==',')c='.';wchar_t*e;double d=wcstod(s.c_str(),&e);return s.empty()||*e?0:kurus(d);}
static bool dosyaOku(const wstring&y,string&m,bool&yok){HANDLE f=CreateFileW(y.c_str(),GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,0,0);yok=false;
 if(f==INVALID_HANDLE_VALUE){yok=GetLastError()==ERROR_FILE_NOT_FOUND;return false;}
 DWORD n=GetFileSize(f,0),o=0;bool ok=n<=8<<20;if(ok){m.resize(n);ok=ReadFile(f,&m[0],n,&o,0)&&o==n;}CloseHandle(f);return ok;}
static void yaz(const wchar_t*ad,const string&m,bool bozuk){if(bozuk)return;wstring y=klasor+L"\\"+ad,t=y+L".tmp";
 HANDLE f=CreateFileW(t.c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,0);DWORD n=0;
 bool ok=f!=INVALID_HANDLE_VALUE&&WriteFile(f,m.data(),m.size(),&n,0)&&n==m.size()&&FlushFileBuffers(f);if(f!=INVALID_HANDLE_VALUE)CloseHandle(f);
 if(ok){CopyFileW(y.c_str(),(y+L".bak").c_str(),FALSE);ok=MoveFileExW(t.c_str(),y.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);}
 if(!ok)MessageBoxW(ana,L"KAYDEDİLEMEDİ! Flaşın takılı ve yazılabilir olduğunu kontrol edin.",L"Yasan Market",MB_ICONERROR);}
static bool yukle(const wchar_t*ad,J&j,bool&bozuk){string m;bool yok;if(dosyaOku(klasor+L"\\"+ad,m,yok)&&coz(m,j))return true;
 if(!yok){bozuk=true;MessageBoxW(0,(wstring(ad)+L" okunamadı. Üzerine yazılmayacak; dosyayı veya .bak yedeğini kontrol edin.").c_str(),L"Yasan Market",MB_ICONWARNING);}return false;}
static wstring bugun(){SYSTEMTIME t;GetLocalTime(&t);wchar_t b[16];swprintf(b,16,L"%02d.%02d.%04d",t.wDay,t.wMonth,t.wYear);return b;}
static long long toplam(){long long t=0;for(auto&x:sepet)t+=urun[x.first].f*x.second;return t;}
static void satir(HWND l,int i,const std::vector<wstring>&v){LVITEMW it={};it.mask=LVIF_TEXT;it.iItem=i;it.pszText=(LPWSTR)v[0].c_str();SendMessageW(l,LVM_INSERTITEMW,0,(LPARAM)&it);
 for(size_t s=1;s<v.size();s++){it.iSubItem=s;it.pszText=(LPWSTR)v[s].c_str();SendMessageW(l,LVM_SETITEMTEXTW,i,(LPARAM)&it);}}
static int secili(int id){return SendMessageW(C(id),LVM_GETNEXTITEM,-1,LVNI_SELECTED);}
static wstring hucre(int id,int i,int s){wchar_t b[300]={};LVITEMW it={};it.iSubItem=s;it.pszText=b;it.cchTextMax=300;SendMessageW(C(id),LVM_GETITEMTEXTW,i,(LPARAM)&it);return b;}
static void ustu(){long long v=fiyat(al(ALINAN)),t=toplam();koy(USTU,!v?L"":v<t?L"Eksik: "+TL(t-v):L"Para üstü: "+TL(v-t));}
static void ciz(){HWND l=C(SEPET);SendMessageW(l,LVM_DELETEALLITEMS,0,0);int i=0;
 for(auto&x:sepet){Urun&u=urun[x.first];satir(l,i++,{W(u.ad),TL(u.f),std::to_wstring(x.second),TL(u.f*x.second),W(x.first)});}
 koy(TOPLAM,TL(toplam()));koy(CIRO,L"Bugünkü satış: "+TL(satis[U(bugun())]));ustu();yaz(L"sepet.json",sayiMetni(sepet,false),bozukP);}
static wstring kucuk(wstring s){for(auto&c:s)c=c==L'I'?L'ı':c==L'İ'?L'i':towlower(c);return s;}
static void listele(){HWND l=C(LISTE);SendMessageW(l,LVM_DELETEALLITEMS,0,0);wstring q=kucuk(al(ARA));int i=0;
 for(auto&x:urun)if(kucuk(W(x.first+" "+x.second.ad)).find(q)!=wstring::npos)satir(l,i++,{W(x.first),W(x.second.ad),TL(x.second.f)});}
static void goster(int s){sekme=s;for(int id=BARKOD;id<=L5;id++){bool k=id<=CIRO||id==L1;if(id==DURUM||id==LOGO)continue;ShowWindow(C(id),(k==(s==0))?SW_SHOW:SW_HIDE);}
 if(s)listele();SetFocus(C(s?PB:BARKOD));}
struct Sonuc{string k,ad;};
static DWORD WINAPI ara(LPVOID p){Sonuc*r=(Sonuc*)p;HINTERNET h=WinHttpOpen(L"YasanMarket/2.0",WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,0,0,0);
 if(h){WinHttpSetTimeouts(h,3000,3000,3000,3000);
 for(const wchar_t*d:{L"food",L"products",L"beauty",L"petfood"}){
  HINTERNET c=WinHttpConnect(h,(wstring(L"world.open")+d+L"facts.org").c_str(),443,0);
  HINTERNET q=c?WinHttpOpenRequest(c,L"GET",(L"/api/v2/product/"+W(r->k)+L".json?fields=product_name,product_name_tr,brands,quantity").c_str(),0,0,0,WINHTTP_FLAG_SECURE):0;
  string m;if(q&&WinHttpSendRequest(q,0,0,0,0,0,0)&&WinHttpReceiveResponse(q,0)){char b[4096];DWORD n;while(WinHttpReadData(q,b,sizeof b,&n)&&n&&m.size()<1<<20)m.append(b,n);}
  if(q)WinHttpCloseHandle(q);if(c)WinHttpCloseHandle(c);
  J j;if(coz(m,j)){J&u=j.o["product"];string ad=u.o["product_name_tr"].s;if(ad.empty())ad=u.o["product_name"].s;
   if(!ad.empty()){string marka=u.o["brands"].s;marka=marka.substr(0,marka.find(','));r->ad=(marka.empty()?"":marka+" ")+ad;if(!u.o["quantity"].s.empty())r->ad+=" "+u.o["quantity"].s;break;}}}
 WinHttpCloseHandle(h);}
 PostMessageW(ana,WM_APP,0,(LPARAM)r);return 0;}
static void bul(const string&k){if(k.size()<8||k.size()>14||k.find_first_not_of("0123456789")!=string::npos)return;
 HANDLE t=CreateThread(0,0,ara,new Sonuc{k,""},0,0);if(t)CloseHandle(t);}
static void okut(){string k=kanon(U(al(BARKOD)));koy(BARKOD,L"");if(k.empty())return;
 if(urun.count(k)){bilinmeyen="";sepet[k]++;ciz();msg(W(urun[k].ad)+L" eklendi.");}
 else{bilinmeyen=k;MessageBeep(MB_ICONWARNING);msg(L"Böyle bir ürün bulunmuyor: "+W(k));bul(k);}}
static void formDoldur(){string k=kanon(U(al(PB)));if(k.empty())return;
 if(urun.count(k)){koy(PA,W(urun[k].ad));wstring f=W(para(urun[k].f));koy(PF,f);}else{koy(PA,L"");koy(PF,L"");msg(L"Ürün adı aranıyor…");bul(k);}SetFocus(C(PF));}
static void kaydet(){string k=kanon(U(al(PB))),ad=U(al(PA));long long f=fiyat(al(PF));
 if(k.empty()||ad.empty()||!f){msg(L"Barkod, ürün adı ve geçerli bir fiyat girin.");return;}
 urun[k]={ad,f};yaz(L"urunler.json",urunMetni(urun),bozukU);koy(PB,L"");koy(PA,L"");koy(PF,L"");listele();ciz();msg(W(ad)+L" kaydedildi.");SetFocus(C(PB));}
static void sat(bool nakit){long long t=toplam(),v=fiyat(al(ALINAN));
 if(!t){msg(L"Sepet boş.");return;}if(nakit&&!al(ALINAN).empty()&&v<t){msg(L"Alınan nakit yetersiz.");return;}
 satis[U(bugun())]+=t;yaz(L"satislar.json",sayiMetni(satis,true),bozukS);sepet.clear();wstring u=nakit&&v?L", para üstü "+TL(v-t):L"";koy(ALINAN,L"");ciz();msg(L"Satış tamamlandı: "+TL(t)+u);}
static void yedek(bool al_){wchar_t y[1000]=L"urunler-yedek.json";OPENFILENAMEW o={sizeof o};o.hwndOwner=ana;o.lpstrFilter=L"JSON\0*.json\0";o.lpstrFile=y;o.nMaxFile=1000;o.lpstrDefExt=L"json";o.Flags=OFN_NOCHANGEDIR|(al_?OFN_OVERWRITEPROMPT:OFN_FILEMUSTEXIST);
 if(!(al_?GetSaveFileNameW(&o):GetOpenFileNameW(&o)))return;
 if(al_){msg(CopyFileW((klasor+L"\\urunler.json").c_str(),y,FALSE)?L"Yedek alındı.":L"Yedek alınamadı. Önce bir ürün kaydedin.");return;}
 string m;bool yok;J j;if(!dosyaOku(y,m,yok)||!coz(m,j)){msg(L"Dosya okunamadı.");return;}urunEkle(urun,j);yaz(L"urunler.json",urunMetni(urun),bozukU);listele();ciz();msg(L"Ürünler yüklendi.");}
static HWND yap(const wchar_t*cls,const wchar_t*t,int id,DWORD st){HWND h=CreateWindowExW(wcscmp(cls,L"EDIT")&&wcscmp(cls,WC_LISTVIEWW)?0:WS_EX_CLIENTEDGE,cls,t,WS_CHILD|WS_VISIBLE|st,0,0,0,0,ana,(HMENU)(INT_PTR)id,0,0);SendMessageW(h,WM_SETFONT,(WPARAM)yazi,0);return h;}
static void sutun(int id,const wchar_t*t,int g){static int n[64];LVCOLUMNW c={};c.mask=LVCF_TEXT|LVCF_WIDTH;c.cx=g*dpi/96;c.pszText=(LPWSTR)t;SendMessageW(C(id),LVM_INSERTCOLUMNW,n[id]++,(LPARAM)&c);}
static void yer(int id,int x,int y,int w,int h){MoveWindow(C(id),x*dpi/96,y*dpi/96,w*dpi/96,h*dpi/96,TRUE);}
static void diz(int w,int h){w=w*96/dpi;h=h*96/dpi;int r=w-272,s=w-300;
 yer(TKASA,12,10,120,36);yer(TPANEL,140,10,180,36);yer(DURUM,12,h-40,w-24,30);
 yer(LOGO,r+40,6,180,207);yer(BARKOD,12,60,s-130,36);yer(EKLE,s-110,60,110,36);
 yer(SEPET,12,106,s,h-206);yer(ARTI,12,h-90,70,36);yer(EKSI,90,h-90,70,36);yer(YENI,170,h-90,160,36);
 yer(TOPLAM,r,220,260,60);yer(L1,r,290,260,26);yer(ALINAN,r,318,260,36);yer(USTU,r,360,260,30);yer(NAKIT,r,396,260,44);yer(KART,r,446,260,36);yer(BOSALT,r,488,260,36);yer(CIRO,r,532,260,30);
 yer(L2,12,60,200,24);yer(PB,12,86,200,36);yer(L3,222,60,s-362,24);yer(PA,222,86,s-362,36);yer(L4,s-130,60,142,24);yer(PF,s-130,86,142,36);yer(KAYDET,r,220,260,36);
 yer(L5,12,134,80,30);yer(ARA,100,132,s-88,34);yer(LISTE,12,176,s,h-228);yer(SIL,r,264,260,36);yer(YEDEK,r,310,260,36);yer(YUKLE,r,356,260,36);yer(YER,r,404,260,160);}
static LRESULT CALLBACK proc(HWND h,UINT m,WPARAM wp,LPARAM lp){
 if(m==WM_SIZE&&wp!=SIZE_MINIMIZED){diz(LOWORD(lp),HIWORD(lp));InvalidateRect(h,0,TRUE);return 0;}
 if(m==WM_GETMINMAXINFO){((MINMAXINFO*)lp)->ptMinTrackSize={940*dpi/96,660*dpi/96};return 0;}
 if(m==WM_CTLCOLORSTATIC){HDC d=(HDC)wp;SetBkMode(d,TRANSPARENT);if(GetDlgCtrlID((HWND)lp)==TOPLAM){SetTextColor(d,RGB(255,255,255));SetBkColor(d,RGB(29,74,60));static HBRUSH b=CreateSolidBrush(RGB(29,74,60));return(LRESULT)b;}
  SetTextColor(d,RGB(29,74,60));SetBkColor(d,RGB(255,255,255));return(LRESULT)GetStockObject(WHITE_BRUSH);}
 if(m==WM_APP){Sonuc*r=(Sonuc*)lp;
  if(sekme==0&&r->k==bilinmeyen&&al(BARKOD).empty()&&!r->ad.empty()){goster(1);koy(PB,W(r->k));koy(PA,W(r->ad));koy(PF,L"");msg(L"Ürün adı bulundu. Fiyatını girip kaydedin.");SetFocus(C(PF));}
  else if(sekme==1&&U(al(PB))==r->k&&al(PA).empty()){if(r->ad.empty())msg(L"Bu barkodun adı alınamadı. Adı elle yazın.");else{koy(PA,W(r->ad));msg(L"Ürün adı bulundu. Fiyatını girin.");}}
  delete r;return 0;}
 if(m==WM_NOTIFY){NMLISTVIEW*n=(NMLISTVIEW*)lp;if(n->hdr.idFrom==LISTE&&n->hdr.code==LVN_ITEMCHANGED&&(n->uNewState&LVIS_SELECTED)){wstring k=hucre(LISTE,n->iItem,0);koy(PB,k);Urun&u=urun[U(k)];koy(PA,W(u.ad));koy(PF,W(para(u.f)));}return 0;}
 if(m==WM_COMMAND){int id=LOWORD(wp),ev=HIWORD(wp);
  if(ev==EN_CHANGE){if(id==ALINAN)ustu();if(id==ARA)listele();return 0;}
  if(ev!=BN_CLICKED)return 0;
  if(id==TKASA)goster(0);if(id==TPANEL)goster(1);
  if(id==EKLE){okut();SetFocus(C(BARKOD));}
  if(id==YENI){string k=bilinmeyen;goster(1);koy(PB,W(k));koy(PA,L"");koy(PF,L"");if(!k.empty())formDoldur();}
  if(id==ARTI||id==EKSI){int i=secili(SEPET);if(i<0)msg(L"Önce sepetten bir ürün seçin.");else{string k=U(hucre(SEPET,i,4));sepet[k]+=id==ARTI?1:-1;if(sepet[k]<=0)sepet.erase(k);ciz();if(sepet.count(k)){LVITEMW it={};it.stateMask=it.state=LVIS_SELECTED;SendMessageW(C(SEPET),LVM_SETITEMSTATE,std::distance(sepet.begin(),sepet.find(k)),(LPARAM)&it);}}}
  if(id==NAKIT||id==KART){sat(id==NAKIT);SetFocus(C(BARKOD));}
  if(id==BOSALT){sepet.clear();koy(ALINAN,L"");ciz();SetFocus(C(BARKOD));}
  if(id==KAYDET)kaydet();
  if(id==SIL){string k=kanon(U(al(PB)));if(urun.count(k)&&MessageBoxW(h,(W(urun[k].ad)+L" silinsin mi?").c_str(),L"Yasan Market",MB_YESNO|MB_ICONQUESTION)==IDYES){urun.erase(k);sepet.erase(k);yaz(L"urunler.json",urunMetni(urun),bozukU);koy(PB,L"");koy(PA,L"");koy(PF,L"");listele();ciz();}}
  if(id==YEDEK)yedek(true);if(id==YUKLE)yedek(false);return 0;}
 if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
 return DefWindowProcW(h,m,wp,lp);}
int WINAPI wWinMain(HINSTANCE hi,HINSTANCE,PWSTR,int goster_){
 CreateMutexW(0,TRUE,L"Local\\YasanMarketTek");if(GetLastError()==ERROR_ALREADY_EXISTS){MessageBoxW(0,L"Yasan Market zaten açık.",L"Yasan Market",0);return 0;}
 SetProcessDPIAware();HDC d=GetDC(0);dpi=GetDeviceCaps(d,LOGPIXELSX);ReleaseDC(0,d);InitCommonControls();
 wchar_t p[1024];DWORD n=GetModuleFileNameW(0,p,1024);if(!n||n>=1024)return 1;klasor.assign(p,wcsrchr(p,L'\\'));
 HANDLE t=CreateFileW((klasor+L"\\yazma-denemesi.tmp").c_str(),GENERIC_WRITE,0,0,CREATE_ALWAYS,FILE_FLAG_DELETE_ON_CLOSE,0);
 if(t==INVALID_HANDLE_VALUE){if(!GetEnvironmentVariableW(L"LOCALAPPDATA",p,900))return 1;klasor=wstring(p)+L"\\YasanMarket";CreateDirectoryW(klasor.c_str(),0);}else CloseHandle(t);
 J j;if(yukle(L"urunler.json",j,bozukU))urunEkle(urun,j);
 if(yukle(L"satislar.json",j,bozukS))for(auto&x:j.o)satis[x.first]=kurus(x.second.n);
 if(yukle(L"sepet.json",j,bozukP))for(auto&x:j.o){std::string k=kanon(x.first);if(urun.count(k)&&x.second.n>=1&&x.second.n<100000)sepet[k]=(long long)x.second.n;}
 if(bozukU)bozukP=true;
 WNDCLASSW wc={};wc.lpfnWndProc=proc;wc.hInstance=hi;wc.lpszClassName=L"YasanMarket";wc.hIcon=LoadIconW(hi,MAKEINTRESOURCEW(1));wc.hCursor=LoadCursorW(0,IDC_ARROW);wc.hbrBackground=(HBRUSH)GetStockObject(WHITE_BRUSH);RegisterClassW(&wc);
 yazi=CreateFontW(-18*dpi/96,0,0,0,400,0,0,0,1,0,0,5,0,L"Segoe UI");buyuk=CreateFontW(-40*dpi/96,0,0,0,700,0,0,0,1,0,0,5,0,L"Segoe UI");
 ana=CreateWindowExW(0,L"YasanMarket",L"Yasan Market",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,CW_USEDEFAULT,CW_USEDEFAULT,1100*dpi/96,740*dpi/96,0,0,hi,0);
 auto dug=[](const wchar_t*s,int id){yap(L"BUTTON",s,id,WS_TABSTOP);};auto ed=[](int id){yap(L"EDIT",L"",id,WS_TABSTOP|ES_AUTOHSCROLL);};auto et=[](const wchar_t*s,int id){yap(L"STATIC",s,id,0);};
 auto lv=[](int id){yap(WC_LISTVIEWW,L"",id,WS_TABSTOP|LVS_REPORT|LVS_SINGLESEL|LVS_SHOWSELALWAYS);SendMessageW(C(id),LVM_SETEXTENDEDLISTVIEWSTYLE,0,LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);};
 dug(L"Kasa",TKASA);dug(L"Yönetici paneli",TPANEL);ed(BARKOD);dug(L"Ekle",EKLE);dug(L"+ Ürün ekle",YENI);lv(SEPET);dug(L"+",ARTI);dug(L"−",EKSI);
 yap(L"STATIC",L"",TOPLAM,SS_RIGHT);SendMessageW(C(TOPLAM),WM_SETFONT,(WPARAM)buyuk,0);et(L"Alınan nakit (₺)",L1);ed(ALINAN);et(L"",USTU);dug(L"Nakit satışı tamamla",NAKIT);dug(L"Kartla ödendi",KART);dug(L"Sepeti boşalt",BOSALT);et(L"",CIRO);et(L"Barkodu okutun.",DURUM);
 yap(L"STATIC",L"",LOGO,SS_BITMAP);logo=(HBITMAP)LoadImageW(hi,MAKEINTRESOURCEW(2),IMAGE_BITMAP,180*dpi/96,207*dpi/96,0);SendMessageW(C(LOGO),STM_SETIMAGE,IMAGE_BITMAP,(LPARAM)logo);
 et(L"Ara",L5);ed(ARA);lv(LISTE);et(L"Barkod (okutup Enter)",L2);ed(PB);et(L"Ürün adı",L3);ed(PA);et(L"Fiyat (₺)",L4);ed(PF);dug(L"Ürünü kaydet",KAYDET);dug(L"Seçili ürünü sil",SIL);dug(L"Ürünleri yedekle",YEDEK);dug(L"Yedekten yükle",YUKLE);et((L"Veri klasörü: "+klasor).c_str(),YER);
 sutun(SEPET,L"Ürün",300);sutun(SEPET,L"Fiyat",110);sutun(SEPET,L"Adet",70);sutun(SEPET,L"Tutar",120);sutun(SEPET,L"Barkod",150);
 sutun(LISTE,L"Barkod",170);sutun(LISTE,L"Ürün adı",410);sutun(LISTE,L"Fiyat",120);
 RECT r;GetClientRect(ana,&r);diz(r.right,r.bottom);ShowWindow(ana,goster_);goster(0);ciz();
 MSG mm;while(GetMessageW(&mm,0,0,0)>0){
  if(mm.message==WM_KEYDOWN&&mm.wParam==VK_RETURN){int id=GetDlgCtrlID(GetFocus());
   if(id==BARKOD){okut();continue;}if(id==PB){formDoldur();continue;}if(id==PA||id==PF){kaydet();continue;}}
  if(!IsDialogMessageW(ana,&mm)){TranslateMessage(&mm);DispatchMessageW(&mm);}}
 return 0;}
