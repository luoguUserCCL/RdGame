#include<bits/stdc++.h>
#include<bits/extc++.h>
#include<windows.h>
#include<bcrypt.h>
#include<unistd.h>
#include<fcntl.h>
#include<conio.h>
#pragma GCC target("avx2")
#pragma GCC optimize("unroll-loops,tree-vectorize")
using namespace std;
using namespace __gnu_cxx;
using namespace literals::chrono_literals;
using this_thread::sleep_for;
using genType=sfmt216091;
template<typename T,size_t N>
NTSTATUS FillWithRandom(array<T,N>&data)noexcept{
        static_assert(is_trivially_copyable<T>::value,"T must be trivially copyable for secure random fill");
        return BCryptGenRandom(nullptr,reinterpret_cast<PUCHAR>(data.data()),static_cast<ULONG>(sizeof(T)*N),BCRYPT_USE_SYSTEM_PREFERRED_RNG);
}
namespace IO{
        template<int BUFF_SIZE=1<<20>
        class Scanner{
                #define gc()(p1==p2&&(p2=in+read(handle,p1=in,BUFF_SIZE))<=in?(eof=1,4):*p1++)
                bool eof;
                int handle;
                char*in,*p1,*p2;
                static inline int issp(int _Ch){
                        return _Ch==32||unsigned(_Ch-9)<=4u;
                }
                static inline int isgr(int _Ch){
                        return unsigned(_Ch-33)<=93u;
                }
                public:
                        ~Scanner(){
                                delete[]in;
                        }
                        Scanner(int InputHandle=0){
                                handle=InputHandle,p1=p2=in=new char[BUFF_SIZE],eof=0;
                        }
                        bool is_eof(){
                                return eof;
                        }
                        operator bool(){
                                return!eof;
                        }
                        char peek(){
                                if(eof)return 4;
                                return p1==p2&&(p2=in+read(handle,p1=in,BUFF_SIZE))<=in?(eof=1,4):*p1;
                        }
                        void operator()(string&t){
                                if(eof)return;
                                int ch;t="";
                                while(issp(ch=gc()));
                                if(eof)return;
                                t+=ch;
                                while(isgr(ch=gc()))
                                        t+=ch;
                        }
                        void operator()(char*t){
                                if(eof)return;
                                int ch;
                                while(issp(ch=gc()));
                                if(eof)return;
                                *t++=ch;
                                while(isgr(ch=gc()))*t++=ch;
                                *t=0;
                        }
                        template<typename T>
                        typename enable_if<is_integral<T>::value,void>::type operator()(T&t){
                                if(eof)return;
                                int ch;bool f=0;
                                while(issp(ch=gc()));
                                if(eof)return;
                                ch==45&&(t=0,f=1)||(t=ch^48);
                                while(isgr(ch=gc()))t=t*10+(ch^48);
                                f&&(t=-t);
                        }
                        template<typename T>
                        typename enable_if<is_floating_point<T>::value,void>::type operator()(T&t){
                                if(eof)return;
                                int ch;bool f=0;
                                while(issp(ch=gc()));
                                if(eof)return;
                                ch==45&&(t=0,f=1)||(t=ch^48);
                                while(isgr(ch=gc())&&ch!=46)t=t*10+(ch^48);
                                if(ch!=46){f&&t=-t;return;}
                                T base=1;
                                while(isgr(ch=gc()))t=t+(base/=10)*(ch^48);
                                f&&t=-t;
                        }
                        void operator()(char&t){t=gc();}
                        template<typename T,typename...R>void operator()(T&t,R&...r){
                                operator()(t),operator()(r...);
                        }
                        template<typename T>T next(){
                                T x{};operator()(x);return x;
                        }
                #undef gc
        };
        template<int BUFF_SIZE=1<<20>
        class Printer{
                int handle;
                char*out,*p3;
                #define pc(ch)(p3==(out+BUFF_SIZE)&&write(handle,p3=out,BUFF_SIZE),*p3++=(ch))
                public:
                        int pro;
                        Printer(int OutputHandle=1){
                                handle=OutputHandle,p3=out=new char[BUFF_SIZE],pro=6;
                        }
                        ~Printer(){
                                p3-out&&write(handle,out,p3-out);delete[]out;
                        }
                        void flush(){
                                p3-out&&(write(handle,out,p3-out),p3=out);
                        }
                        void operator()(const string&t){
                                for(int i=0,l=t.size();i<l;i++)pc(t[i]);
                        }
                        void operator()(const char*t){
                                while(*t)pc(*t++);
                        }
                        void operator()(char*t){
                                while(*t)pc(*t++);
                        }
                        template<typename T>
                        typename enable_if<is_integral<T>::value,void>::type operator()(T t){
                                if(!t){pc(48);return;}
                                bool flag=is_signed<T>::value&&!T(t<<1);
                                flag&&(t/=10);
                                t<0&&(pc(45),t=-t);
                                char ch[256]={};int cnt=255;
                                while(t)ch[--cnt]=t%10^48,t/=10;
                                operator()(ch+cnt);
                                flag&&(pc(56),1);
                        }
                        template<typename T>
                        typename enable_if<is_floating_point<T>::value,void>::type putf(T t,int p){
                                if(isnan(t)){operator()("nan");return;}
                                if(isinf(t)){operator()("inf");return;}
                                t<0&&(pc(45),t=-t);
                                t=rint(t*pow(1e1,p));
                                char buf[256]={};int cnt=0;
                                while(t>0){T zh=floor(t/10);buf[cnt++]=48^int(t-zh*10),t=zh;}
                                while(cnt<=p)buf[cnt++]=48;
                                while(cnt--)pc(buf[cnt]),cnt==p&&p&&pc(46);
                        }
                        template<typename T>
                        typename enable_if<is_floating_point<T>::value,void>::type operator()(T t){putf(t,pro);}
                        void operator()(char t){pc(t);}
                        template<typename T,typename...R>void operator()(const T&t,const R&...r){
                                operator()(t),operator()(r...);
                        }
                #undef pc
        };
}
int flipNum(int x){
        char str[9];
        itoa(x,str,10);
        int len=strlen(str);
        for(int i=0;i<len/2;i++)swap(str[i],str[len-1-i]);
        return atoi(str);
}
int editNum(int x,int pos,int delta){
        char str[9];
        itoa(x,str,10);
        int len=strlen(str);
        if(pos<0||pos>=len)return x;
        int d=str[pos]-'0';
        d=(d+delta%10+10)%10;
        str[pos]=d+'0';
        return atoi(str);
}
#include"ai_header_template.h"
signed main(){
        system("chcp 65001 >nul 2>nul");
        IO::Scanner<>sc;
        IO::Printer<>pr;
        array<unsigned,genType::state_size>data;
        FillWithRandom(data);
        seed_seq seq(data.begin(),data.end());
        genType gen(seq);
        uniform_int_distribution<unsigned>dist(0u,999999u);
        auto flip=[](int x){
                char str[9];
                itoa(x,str,10);
                int jiajian=0,last=0;
                bool has=0;
                for(int i=1;str[i];i++)
                        if(str[i]>str[i-1]){
                                if(jiajian==-1)last++;
                                jiajian=1;
                        }else if(str[i]<str[i-1]){
                                if(jiajian==1)last++;
                                jiajian=-1;
                        }else has=1;
                if(last<=1)return 1;
                return 0;
        };
        map<multiset<int>,int>calc;
        calc[multiset<int>({2})]=0;
        calc[multiset<int>({3})]=0;
        calc[multiset<int>({4})]=1;
        calc[multiset<int>({5})]=1;
        calc[multiset<int>({6})]=3;
        calc[multiset<int>({2,2})]=1;
        calc[multiset<int>({2,3})]=1;
        calc[multiset<int>({2,4})]=3;
        calc[multiset<int>({3,3})]=2;
        calc[multiset<int>({2,2,2})]=3;
        auto reroll=[&calc](int x){
                char str[9];
                itoa(x,str,10);
                multiset<int>s;
                int a[10]={};
                for(int i=0;str[i];i++)a[str[i]^48]++;
                for(int i=0;i<10;i++)if(a[i]>=2)s.insert(a[i]);
                return calc[s];
        };
        auto edit=[](int x){
                char str[9];
                itoa(x,str,10);
                int a[10]={},ans=0;
                for(int i=0;str[i];i++)a[str[i]^48]++;
                for(int i=0;i<10;i++)ans+=max(0,a[i]-2);
                return ans;
        };
        auto change=[](int x){
                char str[9];
                itoa(x,str,10);
                int last=str[0],alpl=0,almi=0,ans=0;
                for(int i=1;str[i];i++){
                        if((str[i]-last+10)%10==1)alpl++;
                        else ans+=max(alpl-1,0),alpl=0;
                        if((str[i]-last+10)%10==9)almi++;
                        else ans+=max(almi-1,0),almi=0;
                        last=str[i];
                }
                return ans+max(alpl-1,0)+max(almi-1,0);
        };
        bool hit[100]={};
        hit[69]=hit[78]=hit[91]=1;
        auto hurt=[&hit](int x){
                int hits=0;
                char str[9]={};
                itoa(x,str,10);
                for(int i=0;str[i];i++)
                        for(int j=i+1;str[j];j++)
                                hits+=hit[(str[i]^48)*10+(str[j]^48)];
                return hits;
        };
        const char*clear="\x1b[2J\x1b[3J\x1b[H";
        pr("请输入真人玩家数量：");
        pr.flush();
        int humanCount=sc.next<int>();
        if(humanCount<0)humanCount=0;
        pr("请输入AI玩家数量：");
        pr.flush();
        int aiCount=sc.next<int>();
        if(aiCount<0)aiCount=0;
        if(humanCount>10){
                pr("真人玩家数量超过10人，已自动调整为10人，AI数量设为0。\n");
                pr.flush();
                humanCount=10;aiCount=0;
        }else{
                if(humanCount+aiCount<2){
                        int need=2-humanCount-aiCount;
                        pr("玩家总数不足2人，已自动增加",need,"个AI玩家。\n");
                        pr.flush();
                        aiCount+=need;
                }
                if(humanCount+aiCount>10){
                        int excess=humanCount+aiCount-10;
                        pr("玩家总数超过10人，已自动减少",excess,"个AI玩家。\n");
                        pr.flush();
                        aiCount-=excess;
                        if(aiCount<0)aiCount=0;
                }
        }
        int difficulty=2;
        if(aiCount>0){
                pr("请选择AI难度：1=简单 2=普通 3=困难：");
                pr.flush();
                difficulty=sc.next<int>();
                if(difficulty<1||difficulty>3)difficulty=2;
        }
        pr("请选择游戏模式：1=乱斗模式 2=身份模式：");
        pr.flush();
        int gameMode=sc.next<int>();
        if(gameMode!=2)gameMode=1;
        if(gameMode==2&&humanCount+aiCount<4){
                pr("身份模式至少需要4人，已切换为乱斗模式。\n");
                pr.flush();
                gameMode=1;
        }
        pr(clear);pr.flush();
        int num=humanCount+aiCount;
        vector<int>HP(num,10),extra_HP(num,0),fl(num,0),ed(num,0),re(num,0),ch(num,0);
        vector<char>is_ai(num,0);
        for(int i=humanCount;i<num;i++)is_ai[i]=1;
        {
                vector<int>perm(num);
                for(int i=0;i<num;i++)perm[i]=i;
                shuffle(perm.begin(),perm.end(),gen);
                vector<char>tmp_ai(num);
                for(int i=0;i<num;i++)tmp_ai[i]=is_ai[perm[i]];
                for(int i=0;i<num;i++)is_ai[i]=tmp_ai[i];
        }
        int sumHP=num*10;
        int turnCount=0;
        vector<int>identity(num,0);
        vector<char>revealed(num,0);
        auto printHP=[&](){
                vector<int>w(num,0);
                for(int j=0;j<num;j++){
                        string hp_str=extra_HP[j]>0?std::to_string(HP[j])+"+"+std::to_string(extra_HP[j]):std::to_string(HP[j]);
                        int type_w=is_ai[j]?2:6;
                        if(gameMode==2){
                                int ident_w=0;
                                if(revealed[j]||identity[j]==1){
                                        ident_w=identity[j]==2?5:3;
                                }else{
                                        ident_w=1;
                                }
                                type_w=max(type_w,ident_w);
                        }
                        w[j]=max({(int)hp_str.size(),(int)std::to_string(fl[j]).size(),(int)std::to_string(ed[j]).size(),(int)std::to_string(re[j]).size(),(int)std::to_string(ch[j]).size(),type_w});
                }
                auto get_pad=[&](const string&s,int j){
                        int len=w[j]-(int)s.size();
                        return len>0?string(len,' ')+s:s;
                };
                pr("HP     : ");
                for(int j=0;j<num;j++){
                        string hp_str=extra_HP[j]>0?std::to_string(HP[j])+"+"+std::to_string(extra_HP[j]):std::to_string(HP[j]);
                        pr(get_pad(hp_str,j),"|\n"[j==num-1]);
                }
                pr("flip   : ");
                for(int j=0;j<num;j++)
                        pr(get_pad(std::to_string(fl[j]),j),"|\n"[j==num-1]);
                pr("edit   : ");
                for(int j=0;j<num;j++)
                        pr(get_pad(std::to_string(ed[j]),j),"|\n"[j==num-1]);
                pr("reroll : ");
                for(int j=0;j<num;j++)
                        pr(get_pad(std::to_string(re[j]),j),"|\n"[j==num-1]);
                pr("change : ");
                for(int j=0;j<num;j++)
                        pr(get_pad(std::to_string(ch[j]),j),"|\n"[j==num-1]);
                pr("seat   : ");
                for(int j=0;j<num;j++)
                        pr(get_pad(std::to_string(j+1),j),"|\n"[j==num-1]);
                pr("type   : ");
                for(int j=0;j<num;j++)
                        pr(get_pad(is_ai[j]?"AI":"Person",j),"|\n"[j==num-1]);
                if(gameMode==2){
                        pr("ident  : ");
                        for(int j=0;j<num;j++){
                                string idStr;
                                if(revealed[j]){
                                        if(identity[j]==1)idStr="Zhu";
                                        else if(identity[j]==2)idStr="Zhong";
                                        else if(identity[j]==3)idStr="Nei";
                                        else idStr="Fan";
                                }else{
                                        if(identity[j]==1)idStr="Zhu";
                                        else idStr="?";
                                }
                                pr(get_pad(idStr,j),"|\n"[j==num-1]);
                        }
                }
        };
        if(gameMode==2){
                int nZhong,nNei,nFan;
                if(num<=4){nZhong=1;nNei=1;nFan=1;}
                else if(num==5){nZhong=1;nNei=1;nFan=2;}
                else if(num==6){nZhong=2;nNei=1;nFan=2;}
                else if(num==7){nZhong=2;nNei=1;nFan=3;}
                else if(num==8){nZhong=2;nNei=2;nFan=3;}
                else if(num==9){nZhong=3;nNei=1;nFan=4;}
                else{nZhong=3;nNei=2;nFan=4;}
                vector<int>roles;
                roles.push_back(1);
                for(int i=0;i<nZhong;i++)roles.push_back(2);
                for(int i=0;i<nNei;i++)roles.push_back(3);
                for(int i=0;i<nFan;i++)roles.push_back(4);
                shuffle(roles.begin(),roles.end(),gen);
                for(int i=0;i<num;i++)identity[i]=roles[i];
                for(int i=1;i<num;i++){
                        if(identity[i]==1){
                                identity[0]=1;identity[i]=roles[0];break;
                        }
                }
                revealed[0]=1;
                HP[0]+=2;
                sumHP+=2;
                for(int k=0;k<num;k++){
                        if(!is_ai[k]){
                                pr(clear);pr.flush();
                                printHP();
                                pr.flush();
                                pr("玩家",k+1,"，按下任意键获取你的身份\n");
                                pr.flush();
                                getch();
                                const char*roleName="";
                                if(identity[k]==1)roleName="主公";
                                else if(identity[k]==2)roleName="忠臣";
                                else if(identity[k]==3)roleName="内奸";
                                else roleName="反贼";
                                pr("你的身份是：",roleName,"\n");
                                pr.flush();
                                getch();
                        }
                }
        }
        auto dealDmg=[&](int target,int dmg,int killer){
                bool was_alive=HP[target]+extra_HP[target]>0;
                int actual=0;
                if(extra_HP[target]>=dmg){
                        extra_HP[target]-=dmg;
                        actual=dmg;
                }else{
                        actual=extra_HP[target];
                        dmg-=extra_HP[target];
                        extra_HP[target]=0;
                        int base_dmg=min(dmg,HP[target]);
                        HP[target]-=base_dmg;
                        actual+=base_dmg;
                }
                sumHP-=actual;
                if(was_alive&&HP[target]+extra_HP[target]<=0){
                        if(killer>=0&&killer!=target){
                                if(gameMode==2&&identity[target]==4){
                                        pr("玩家",target+1,"(反贼)被击杀！道具全部弃置\n");
                                        pr("  flip-",fl[target]," edit-",ed[target]," reroll-",re[target]," change-",ch[target],"\n");
                                        fl[target]=0;ed[target]=0;re[target]=0;ch[target]=0;
                                        int bc=0;
                                        if(is_ai[killer])bc=AI::choosePostItem(num,killer,HP,extra_HP,fl,ed,re,ch,turnCount,0,0,gen,difficulty,gameMode,&identity);
                                        else{pr("玩家",killer+1,"击杀反贼！自选道具：1=flip 2=edit 3=reroll 4=change：");pr.flush();bc=sc.next<int>();}
                                        if(bc==1)fl[killer]++;
                                        else if(bc==2)ed[killer]++;
                                        else if(bc==3)re[killer]++;
                                        else if(bc==4)ch[killer]++;
                                        pr("玩家",killer+1,"获得额外道具！\n");
                                }else if(gameMode==2&&identity[target]==2&&identity[killer]==1){
                                        pr("玩家",target+1,"(忠臣)被主公击杀！道具弃置\n");
                                        pr("  flip-",fl[target]," edit-",ed[target]," reroll-",re[target]," change-",ch[target],"\n");
                                        fl[target]=0;ed[target]=0;re[target]=0;ch[target]=0;
                                        fl[killer]=0;ed[killer]=0;re[killer]=0;ch[killer]=0;
                                        pr("主公清空所有道具！\n");
                                }else{
                                        fl[killer]+=fl[target];ed[killer]+=ed[target];re[killer]+=re[target];ch[killer]+=ch[target];
                                        pr("玩家",target+1,"被击杀！道具全部归玩家",killer+1,"所有\n");
                                        pr("  flip+",fl[target]," edit+",ed[target]," reroll+",re[target]," change+",ch[target],"\n");
                                        fl[target]=0;ed[target]=0;re[target]=0;ch[target]=0;
                                }
                        }else{
                                pr("玩家",target+1,"死亡！道具全部弃置\n");
                                pr("  flip-",fl[target]," edit-",ed[target]," reroll-",re[target]," change-",ch[target],"\n");
                                fl[target]=0;ed[target]=0;re[target]=0;ch[target]=0;
                        }
                        if(gameMode==2&&!revealed[target]){
                                revealed[target]=1;
                                const char*rn="";
                                if(identity[target]==1)rn="主公";
                                else if(identity[target]==2)rn="忠臣";
                                else if(identity[target]==3)rn="内奸";
                                else rn="反贼";
                                pr("玩家",target+1,"的身份是：",rn,"\n");
                        }
                }
                return actual;
        };
        while(true){
                int alive_count=0;
                int winner=-1;
                for(int k=0;k<num;k++){
                        if(HP[k]+extra_HP[k]>0){
                                alive_count++;
                                winner=k;
                        }
                }
                bool gameEnd=false;
                int winSide=0;
                if(gameMode==2){
                        bool zhuAlive=false,fanAlive=false,neiAlive=false,zhongAlive=false;
                        for(int k=0;k<num;k++){
                                if(HP[k]+extra_HP[k]>0){
                                        if(identity[k]==1)zhuAlive=true;
                                        else if(identity[k]==2)zhongAlive=true;
                                        else if(identity[k]==3)neiAlive=true;
                                        else if(identity[k]==4)fanAlive=true;
                                }
                        }
                        if(!zhuAlive){
                                gameEnd=true;winSide=2;
                        }else if(!fanAlive&&!neiAlive){
                                gameEnd=true;winSide=1;
                        }else if(!fanAlive&&!zhongAlive&&neiAlive){
                                gameEnd=true;winSide=3;
                        }
                }else{
                        if(alive_count<=1||turnCount>=200)gameEnd=true;
                }
                if(gameEnd){
                        pr(clear);pr.flush();
                        for(int k=0;k<num;k++)revealed[k]=1;
                        printHP();
                        pr.flush();
                        if(gameMode==2){
                                if(winSide==1){
                                        pr("主公阵营获胜！\n");
                                }else if(winSide==2){
                                        pr("反贼阵营获胜！\n");
                                }else{
                                        pr("内奸阵营获胜！\n");
                                }
                                pr("\n--- 身份公布 ---\n");
                                for(int k=0;k<num;k++){
                                        const char*rn="";
                                        if(identity[k]==1)rn="主公";
                                        else if(identity[k]==2)rn="忠臣";
                                        else if(identity[k]==3)rn="内奸";
                                        else rn="反贼";
                                        pr("玩家",k+1,"：",rn,"\n");
                                }
                        }else{
                                if(turnCount>=200&&alive_count>1){
                                        int best_hp=-1;winner=-1;
                                        for(int k=0;k<num;k++){
                                                if(HP[k]+extra_HP[k]>best_hp){
                                                        best_hp=HP[k]+extra_HP[k];winner=k;
                                                }
                                        }
                                        pr("回合数达上限，按血量判定胜负！\n");
                                        pr("玩家 ",winner+1,is_ai[winner]?"(AI)":""," 获胜！\n");
                                }else if(alive_count==1){
                                        pr("玩家 ",winner+1,is_ai[winner]?"(AI)":""," 获胜！\n");
                                }else{
                                        pr("没有玩家存活，游戏结束！\n");
                                }
                        }
                        pr.flush();
                        getch();
                        break;
                }
                for(int i=0;i<num;i++){
                        if(HP[i]+extra_HP[i]<=0)continue;
                        if(gameMode==2){
                                bool zhuA=false,fanA=false,neiA=false,zhongA=false;
                                for(int k=0;k<num;k++)if(HP[k]+extra_HP[k]>0){
                                        if(identity[k]==1)zhuA=true;else if(identity[k]==2)zhongA=true;else if(identity[k]==3)neiA=true;else if(identity[k]==4)fanA=true;
                                }
                                if(!zhuA||(!fanA&&!neiA)||(!fanA&&!zhongA&&neiA))break;
                        }else{
                                int live=0;
                                for(int k=0;k<num;k++)if(HP[k]+extra_HP[k]>0)live++;
                                if(live<=1)break;
                        }
                        int atk=-1;
                        if(is_ai[i]){
                                pr(clear);pr.flush();
                                printHP();
                                pr.flush();
                                pr("现在是AI玩家",i+1,"的回合\n");
                                pr("AI思考中...\n");
                                pr.flush();
                                sleep_for(1800ms);
                                atk=AI::chooseTarget(num,i,HP,extra_HP,fl,ed,re,ch,turnCount,gen,difficulty,gameMode,&identity);
                                if(atk<0||atk>=num||HP[atk]+extra_HP[atk]<=0){
                                        for(int k=0;k<num;k++){
                                                if(k!=i&&HP[k]+extra_HP[k]>0){atk=k;break;}
                                        }
                                }
                                pr("AI玩家",i+1,"选择攻击玩家",atk+1,"\n");
                                pr.flush();
                                sleep_for(1400ms);
                        }else{
                                pr(clear);pr.flush();
                                printHP();
                                pr.flush();
                                pr("现在是玩家",i+1,"的回合，你要攻击：");
                                pr.flush();
                                valid:atk=sc.next<int>()-1;
                                if(atk<0||atk>=num||HP[atk]+extra_HP[atk]<=0){
                                        pr("该玩家不存在或已死亡\n");
                                        pr.flush();
                                        sleep_for(2s);
                                        pr(clear);pr.flush();
                                        printHP();
                                        pr.flush();
                                        pr("现在是玩家",i+1,"的回合，你要攻击：");
                                        pr.flush();
                                        goto valid;
                                }
                        }
                        if(is_ai[i]){
                                pr("AI玩家",i+1,"正在抽数...\n");
                                pr.flush();
                                sleep_for(1200ms);
                        }else{
                                pr(clear,"请按任意键获取随机数：");
                                pr.flush();
                                getch();
                        }
                        pr(clear);pr.flush();
                        int ran=dist(gen);
                        int nhurt=hurt(ran),nflip=flip(ran),nedit=edit(ran),nreroll=reroll(ran),nchange=change(ran);
                        int digits=(ran==0)?1:(int)log10(ran)+1;
                        if(digits==5)nhurt<<=1;
                        pr(is_ai[i]?"AI玩家":"玩家",i+1,"的随机数是 ",ran,"\n命中数：",nhurt,"\n");
                        pr("等待所有玩家决定是否使用道具...\n");
                        pr.flush();
                        sleep_for(1500ms);
                        int current_start=i;
                        bool round_used=true;
                        while(round_used){
                                round_used=false;
                                int last_user_in_round=-1;
                                for(int step=0;step<num;step++){
                                        int j=(current_start+step)%num;
                                        if(HP[j]+extra_HP[j]<=0)continue;
                                        bool canUseAny=(j==i)?(fl[j]>0||ed[j]>0||re[j]>0||ch[j]>0):(j==atk?(fl[j]>0||ch[j]>0):(fl[j]>0));
                                        if(!canUseAny)continue;
                                        bool useTools=false;
                                        if(is_ai[j]){
                                                bool uf=false,ue=false,ur=false,uc=false;
                                                AI::decideItems(num,j,HP,extra_HP,fl,ed,re,ch,turnCount,ran,nhurt,gen,difficulty,uf,ue,ur,uc,j==i,atk,(atk==i));
                                                if(j==i){
                                                        useTools=(uf&&fl[j]>0)||(ue&&ed[j]>0)||(ur&&re[j]>0)||(uc&&ch[j]>0);
                                                }else{
                                                        useTools=(uf&&fl[j]>0)||(uc&&ch[j]>0);
                                                }
                                                if(useTools){
                                                        pr(clear);pr.flush();
                                                        pr("当前数字：",ran,"  命中数：",nhurt,"  攻击目标：玩家",atk+1,"\n");
                                                printHP();
                                                        pr(is_ai[j]?"AI玩家":"玩家",j+1,"，你当前拥有：flip=",fl[j]," edit=",ed[j]," reroll=",re[j]," change=",ch[j],"\n");
                                                        pr("AI玩家",j+1,"选择使用道具\n");
                                                        pr.flush();
                                                        sleep_for(1400ms);
                                                }
                                        }else{
                                                pr(clear);pr.flush();
                                                pr("当前数字：",ran,"  命中数：",nhurt,"  攻击目标：玩家",atk+1,"\n");
                                                printHP();
                                                pr("玩家 ",j+1,"，你当前拥有：flip=",fl[j]," edit=",ed[j]," reroll=",re[j]," change=",ch[j],"\n");
                                                if(j==i){
                                                        pr("你是抽数者，可以使用所有道具。是否使用？(y/n)：");
                                                }else{
                                                        pr(j==atk?"你是被攻击者，可以使用flip和change。是否使用？(y/n)：":"你不是抽数者，只能使用flip。是否使用？(y/n)：");
                                                }
                                                pr.flush();
                                                char useTools_c=getch();
                                                pr("\n");
                                                useTools=(useTools_c=='y'||useTools_c=='Y');
                                        }
                                        if(useTools){
                                                bool usingItems=true;
                                                while(usingItems){
                                                        int choice=-1;
                                                        if(is_ai[j]){
                                                                bool uf=false,ue=false,ur=false,uc=false;
                                                                AI::decideItems(num,j,HP,extra_HP,fl,ed,re,ch,turnCount,ran,nhurt,gen,difficulty,uf,ue,ur,uc,j==i,atk,(atk==i));
                                                                if(j==i){
                                                                        // Pure MLP decision: respect uc/ue/uf/ur flags from decideItems().
                                                                        // (Fallback "pick weakest target" rule removed - the MLP decides
                                                                        //  whether change is worth using, and chooseChangeTarget picks the target.)
                                                                        if(uc&&ch[j]>0)choice=4;
                                                                        else if(ue&&ed[j]>0)choice=2;
                                                                        else if(uf&&fl[j]>0)choice=1;
                                                                        else if(ur&&re[j]>0)choice=3;
                                                                        else choice=0;
                                                                }else{
                                                                        choice=(uf&&fl[j]>0)?1:0;
                                                                }
                                                                if(choice==0)usingItems=false;
                                                                if(choice!=0){
                                                                        pr(clear);pr.flush();
                                                                        pr("当前数字：",ran,"  命中数：",nhurt,"  攻击目标：玩家",atk+1,"\n");
                                                printHP();
                                                                        pr("AI玩家",j+1,"使用：");
                                                                        if(choice==1)pr("flip\n");
                                                                        else if(choice==2)pr("edit\n");
                                                                        else if(choice==3)pr("reroll\n");
                                                                        else if(choice==4){
                                                                                pr("change\n");
                                                                                // MLP-based target re-selection: evaluate V(state') for each
                                                                                // candidate target after simulated damage, pick the best.
                                                                                int newatk=AI::chooseChangeTarget(num,j,HP,extra_HP,fl,ed,re,ch,turnCount,ran,nhurt,gen,difficulty,gameMode,&identity);
                                                                                if(newatk>=0&&newatk!=atk){
                                                                                        atk=newatk;
                                                                                        pr("目标变更为玩家",atk+1,"\n");
                                                                                }
                                                                        }
                                                                        pr.flush();
                                                                        sleep_for(1200ms);
                                                                }
                                                        }else{
                                                                pr(clear);pr.flush();
                                                                pr("当前数字：",ran,"  命中数：",nhurt,"  攻击目标：玩家",atk+1,"\n");
                                                printHP();
                                                                pr("玩家 ",j+1,"，你当前拥有：flip=",fl[j]," edit=",ed[j]," reroll=",re[j]," change=",ch[j],"\n");
                                                                if(j==i){
                                                                        pr("选择道具：1=flip 2=edit 3=reroll 4=change 0=结束：");
                                                                }else{
                                                                        pr(j==atk?"选择道具：1=flip 4=change 0=结束：":"选择道具：1=flip 0=结束：");
                                                                }
                                                                pr.flush();
                                                                choice=sc.next<int>();
                                                                if(choice==0){
                                                                        usingItems=false;
                                                                        break;
                                                                }
                                                        }
                                                        bool valid_choice=false;
                                                        if(choice==1&&fl[j]>0){
                                                                fl[j]--;
                                                                ran=flipNum(ran);
                                                                valid_choice=true;
                                                        }else if(choice==2&&ed[j]>0&&j==i){
                                                                int pos,delta;
                                                                if(is_ai[i]){
                                                                        AI::getBestEdit(num,i,HP,extra_HP,fl,ed,re,ch,turnCount,ran,nhurt,pos,delta,gameMode,&identity);
                                                                }else{
                                                                        pr("输入位置（从左起0索引）：");pr.flush();
                                                                        pos=sc.next<int>();
                                                                        pr("输入变化量（+1/-1）：");pr.flush();
                                                                        delta=sc.next<int>();
                                                                }
                                                                ed[j]--;
                                                                ran=editNum(ran,pos,delta);
                                                                valid_choice=true;
                                                        }else if(choice==3&&re[j]>0&&j==i){
                                                                re[j]--;
                                                                ran=dist(gen);
                                                                valid_choice=true;
                                                        }else if(choice==4&&ch[j]>0&&(j==i||j==atk)){
                                                                ch[j]--;
                                                                if(is_ai[j]){
                                                                        int newatk=AI::chooseChangeTarget(num,j,HP,extra_HP,fl,ed,re,ch,turnCount,ran,nhurt,gen,difficulty,gameMode,&identity);
                                                                        if(newatk>=0){
                                                                                atk=newatk;
                                                                                pr("目标变更为玩家",atk+1,"\n");pr.flush();
                                                                        }
                                                                }else{
                                                                        pr("重新选择攻击目标：");pr.flush();
                                                                        int newatk=sc.next<int>()-1;
                                                                        if(newatk<0||newatk>=num||HP[newatk]+extra_HP[newatk]<=0){
                                                                                pr("无效目标，change未消耗\n");pr.flush();
                                                                        }else{
                                                                                atk=newatk;
                                                                                pr("目标变更为玩家",atk+1,"\n");pr.flush();
                                                                        }
                                                                }
                                                                valid_choice=true;
                                                        }
                                                        if(valid_choice){
                                                                nhurt=hurt(ran);nflip=flip(ran);nedit=edit(ran);nreroll=reroll(ran);nchange=change(ran);
                                                                digits=(ran==0)?1:(int)log10(ran)+1;
                                                                if(digits==5)nhurt<<=1;
                                                                round_used=true;
                                                                last_user_in_round=j;
                                                                bool canUse=(j==i)?(fl[j]>0||ed[j]>0||re[j]>0||ch[j]>0):(j==atk?(fl[j]>0||ch[j]>0):(fl[j]>0));
                                                                if(!canUse)usingItems=false;
                                                                if(is_ai[j]&&!canUse)usingItems=false;
                                                        }else if(!is_ai[j]){
                                                                pr("选择无效或道具不足。\n");pr.flush();
                                                                sleep_for(1s);
                                                        }
                                                }
                                        }
                                }
                                if(round_used){
                                        current_start=(last_user_in_round+1)%num;
                                }
                        }
                        pr(clear);pr.flush();
                        pr("最终数字：",ran,"\n命中数：",nhurt,"\n");
                        switch(digits){
                                case 4:{
                                        int choice;
                                        if(is_ai[i]){
                                                choice=AI::choosePostItem(num,i,HP,extra_HP,fl,ed,re,ch,turnCount,ran,nhurt,gen,difficulty,gameMode,&identity);
                                                pr("AI玩家",i+1,"选择道具：");
                                                if(choice==1)pr("flip\n");
                                                else if(choice==2)pr("edit\n");
                                                else if(choice==3)pr("reroll\n");
                                                else if(choice==4)pr("change\n");
                                                else pr("无\n");
                                                pr.flush();
                                                sleep_for(1200ms);
                                        }else{
                                                pr("四位数！选择道具：1=flip 2=edit 3=reroll 4=change：");pr.flush();
                                                choice=sc.next<int>();
                                        }
                                        if(choice==1)fl[i]++;
                                        else if(choice==2)ed[i]++;
                                        else if(choice==3)re[i]++;
                                        else if(choice==4)ch[i]++;
                                        break;
                                }
                                case 3:{
                                        int heal=min(2,10-HP[i]);
                                        HP[i]+=heal;sumHP+=heal;
                                        pr("三位数！恢复了 ",heal," 点HP\n");
                                        break;
                                }
                                case 2:{
                                        int heal=min(4,10-HP[i]);
                                        HP[i]+=heal;sumHP+=heal;
                                        pr("两位数！恢复了 ",heal," 点HP\n");
                                        break;
                                }
                                case 1:{
                                        extra_HP[i]+=10;sumHP+=10;
                                        pr("一位数！获得10点额外HP\n");
                                        break;
                                }
                        }
                        {
                                char str[9];
                                itoa(ran,str,10);
                                int dig[10]={};
                                bool alldiff=true;
                                for(int k=0;str[k];k++){
                                        if(dig[str[k]^48]++)alldiff=false;
                                }
                                if(alldiff){
                                        int heal=min(1,10-HP[i]);
                                        if(heal>0){
                                                HP[i]+=heal;sumHP+=heal;
                                                pr("各数位不同！恢复了 ",heal," 点HP\n");
                                        }
                                }
                        }
                        if(nhurt>0){
                                int actual=dealDmg(atk,nhurt,i);
                                pr("对玩家 ",atk+1," 造成了 ",actual," 点伤害\n");
                        }else if(digits>=5&&atk!=i){
                                int actual=dealDmg(i,1,-1);
                                pr("未命中！失去",actual,"点HP\n");
                        }else{
                                pr("未造成伤害。\n");
                        }
                        fl[i]+=nflip;ed[i]+=nedit;re[i]+=nreroll;ch[i]+=nchange;
                        pr("获得道具：flip+",nflip," edit+",nedit," reroll+",nreroll," change+",nchange,"\n");
                        printHP();
                        pr.flush();
                        // 身份模式：伤害结算后立即检查阵营胜负条件
                        if(gameMode==2){
                                bool zhuA=false,fanA=false,neiA=false,zhongA=false;
                                for(int k=0;k<num;k++)if(HP[k]+extra_HP[k]>0){
                                        if(identity[k]==1)zhuA=true;else if(identity[k]==2)zhongA=true;else if(identity[k]==3)neiA=true;else if(identity[k]==4)fanA=true;
                                }
                                if(!zhuA||(!fanA&&!neiA)||(!fanA&&!zhongA&&neiA))break;
                        }
                        turnCount++;
                        if(is_ai[i]){
                                sleep_for(2000ms);
                        }else{
                                getch();
                        }
                }
        }
        return 0;
}