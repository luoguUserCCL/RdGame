#include<bits/stdc++.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/stat.h>
#include<clocale>
#ifdef _WIN32
  #include<io.h>
  #ifndef O_BINARY
    #define O_BINARY 0
  #endif
#else
  #ifndef O_BINARY
    #define O_BINARY 0
  #endif
  static inline void _setmode(int,int){}
  #define _O_BINARY 0
#endif
#pragma GCC target("avx2")
#pragma GCC optimize("unroll-loops,tree-vectorize,Ofast")
using namespace std;

constexpr int RNG_MAX=999999;
constexpr int IN_DIM=20;
constexpr int HID_DIM=99;
constexpr int NUM_TARGETS=10;
constexpr int NUM_ITEM_OUT=4;
constexpr int NUM_VALUE_OUT=1;
// DIM = target(20*99+99+99*10+10) + item(20*99+99+99*4+4) + post(20*99+99+99*4+4) + value(20*99+99+99*1+1)
//      = 3079 + 2479 + 2479 + 2179 = 10216
constexpr int DIM=10216;
const set<int>HIT_PAIRS={69,78,91};
map<multiset<int>,int>REROLL_TABLE;
const char*H_FILES[]={"weights_melee.h","weights_zhu.h","weights_zhong.h","weights_nei.h","weights_fan.h"};
const char*BIN_FILES[]={"weights_melee.bin","weights_zhu.bin","weights_zhong.bin","weights_nei.bin","weights_fan.bin"};
const char*ROLE_NAMES[]={"","Zhu","Zhong","Nei","Fan"};

void init_tables(){
        REROLL_TABLE[multiset<int>({2})]=0;REROLL_TABLE[multiset<int>({3})]=0;
        REROLL_TABLE[multiset<int>({4})]=1;REROLL_TABLE[multiset<int>({5})]=1;
        REROLL_TABLE[multiset<int>({6})]=3;REROLL_TABLE[multiset<int>({2,2})]=1;
        REROLL_TABLE[multiset<int>({2,3})]=1;REROLL_TABLE[multiset<int>({2,4})]=3;
        REROLL_TABLE[multiset<int>({3,3})]=2;REROLL_TABLE[multiset<int>({2,2,2})]=3;
}

int get_digits(int x){if(x==0)return 1;int c=0;while(x>0){c++;x/=10;}return c;}
int flip_num(int x){if(x==0)return 0;int res=0;while(x>0){res=res*10+x%10;x/=10;}return res;}
int edit_num(int x,int pos,int delta){
        if(x==0){if(pos==0)return (delta%10+10)%10;return 0;}
        int d[6],len=0,temp=x;while(temp>0){d[len++]=temp%10;temp/=10;}
        int idx=len-1-pos;if(idx<0||idx>=len)return x;
        int nd=(d[idx]+delta%10+10)%10;d[idx]=nd;
        int res=0;for(int i=len-1;i>=0;i--)res=res*10+d[i];return res;
}
int hurt(int x){
        if(x==0)return 0;int d[6],len=0,temp=x;while(temp>0){d[len++]=temp%10;temp/=10;}
        int hits=0;
        for(int h=1;h<len;h++)for(int l=0;l<h;l++){
                int v=d[h]*10+d[l];if(v==69||v==78||v==91)hits++;
        }return hits;
}
int flip_bonus(int x){
        if(x<10)return 1;int d[6],len=0,temp=x;while(temp>0){d[len++]=temp%10;temp/=10;}
        int jiajian=0,last=0;
        for(int i=1;i<len;i++){
                int curr=d[len-1-i],prev=d[len-i];
                if(curr>prev){if(jiajian==-1)last++;jiajian=1;}
                else if(curr<prev){if(jiajian==1)last++;jiajian=-1;}
        }return last<=1?1:0;
}
int edit_bonus(int x){
        int a[10]={},temp=x;while(temp>0){a[temp%10]++;temp/=10;}
        int ans=0;for(int i=0;i<10;i++)ans+=max(0,a[i]-2);return ans;
}
int reroll_bonus(int x){
        int a[10]={},temp=x;while(temp>0){a[temp%10]++;temp/=10;}
        multiset<int>ms;for(int i=0;i<10;i++)if(a[i]>=2)ms.insert(a[i]);
        auto it=REROLL_TABLE.find(ms);return it==REROLL_TABLE.end()?0:it->second;
}
int change_bonus(int x){
        if(x<10)return 0;int d[6],len=0,temp=x;while(temp>0){d[len++]=temp%10;temp/=10;}
        int last=d[len-1],alpl=0,almi=0,ans=0;
        for(int i=1;i<len;i++){
                int c=d[len-1-i];
                if((c-last+10)%10==1)alpl++;else{ans+=max(alpl-1,0);alpl=0;}
                if((c-last+10)%10==9)almi++;else{ans+=max(almi-1,0);almi=0;}
                last=c;
        }return ans+max(alpl-1,0)+max(almi-1,0);
}

struct MLP{
        vector<float>W1,b1,W2,b2,z1_cache,a1_cache;
        MLP()=default;
        MLP(int in_dim,int hid_dim,int out_dim,unsigned seed){
                mt19937 rng(seed);normal_distribution<float>nd(0,0.3);
                W1.resize(in_dim*hid_dim);b1.resize(hid_dim);W2.resize(hid_dim*out_dim);b2.resize(out_dim);
                for(auto&v:W1)v=nd(rng);for(auto&v:W2)v=nd(rng);
                z1_cache.resize(hid_dim);a1_cache.resize(hid_dim);
        }
        void forward(const float*in,float*out,int in_dim,int out_dim){
                for(int i=0;i<HID_DIM;i++){
                        float s=b1[i];for(int j=0;j<in_dim;j++)s+=in[j]*W1[j*HID_DIM+i];
                        z1_cache[i]=s;a1_cache[i]=s>0?s:0;
                }
                for(int i=0;i<out_dim;i++){
                        float s=b2[i];for(int j=0;j<HID_DIM;j++)s+=a1_cache[j]*W2[j*out_dim+i];
                        out[i]=(out_dim<=4)?1.0f/(1.0f+expf(-s)):s;
                }
        }
        void load_from_ptr(float*&p){
                memcpy(W1.data(),p,W1.size()*sizeof(float));p+=W1.size();
                memcpy(b1.data(),p,b1.size()*sizeof(float));p+=b1.size();
                memcpy(W2.data(),p,W2.size()*sizeof(float));p+=W2.size();
                memcpy(b2.data(),p,b2.size()*sizeof(float));p+=b2.size();
        }
};
struct AINet{
        MLP target_net,item_net,post_net,value_net;
        AINet()=default;
        AINet(unsigned seed):target_net(IN_DIM,HID_DIM,NUM_TARGETS,seed),
                             item_net(IN_DIM,HID_DIM,NUM_ITEM_OUT,seed+1),
                             post_net(IN_DIM,HID_DIM,NUM_ITEM_OUT,seed+2),
                             value_net(IN_DIM,HID_DIM,NUM_VALUE_OUT,seed+3){}
        void load_from_ptr(float*&p){
                target_net.load_from_ptr(p);item_net.load_from_ptr(p);
                post_net.load_from_ptr(p);value_net.load_from_ptr(p);
        }
        // MLP-based value: V(state | ran=x). Returns sigmoid in (0,1).
        float eval_value(const vector<float>&feat){
                float v;
                value_net.forward(feat.data(),&v,IN_DIM,NUM_VALUE_OUT);
                return v;
        }
};

bool load_bin(const string&path,AINet&net){
        int fd=open(path.c_str(),O_RDONLY|O_BINARY);if(fd<0)return false;
        struct stat st;fstat(fd,&st);if(st.st_size!=DIM*sizeof(float)){close(fd);return false;}
        char*buf=new char[st.st_size];read(fd,buf,st.st_size);close(fd);
        float*p=(float*)buf;net.load_from_ptr(p);
        delete[]buf;return true;
}
void save_bin(const string&path,const AINet&net){
        int fd=open(path.c_str(),O_WRONLY|O_CREAT|O_TRUNC|O_BINARY,0644);if(fd<0)return;
        auto write_vec=[&](const vector<float>&v){write(fd,v.data(),v.size()*sizeof(float));};
        write_vec(net.target_net.W1);write_vec(net.target_net.b1);write_vec(net.target_net.W2);write_vec(net.target_net.b2);
        write_vec(net.item_net.W1);write_vec(net.item_net.b1);write_vec(net.item_net.W2);write_vec(net.item_net.b2);
        write_vec(net.post_net.W1);write_vec(net.post_net.b1);write_vec(net.post_net.W2);write_vec(net.post_net.b2);
        write_vec(net.value_net.W1);write_vec(net.value_net.b1);write_vec(net.value_net.W2);write_vec(net.value_net.b2);
        close(fd);
}
vector<float>parse_array(const char*buf,int buflen,const char*name){
        int namelen=strlen(name);const char*p=buf,*end=buf+buflen;
        while(p<end){
                if(strncmp(p,name,namelen)==0&&p[namelen]=='['){
                        p+=namelen+1;while(p<end&&*p!='{')p++;if(p>=end)return{};p++;
                        vector<float>result;const char*start=p;
                        while(p<end&&*p!='}'){
                                if(*p==','){string s(start,p-start);if(!s.empty()&&s.back()=='f')s.pop_back();result.push_back(stof(s));start=p+1;}p++;
                        }string s(start,p-start);if(!s.empty()&&s.back()=='f')s.pop_back();result.push_back(stof(s));return result;
                }p++;
        }return{};
}
void load_weights(AINet&net,const string&path){
        int fd=open(path.c_str(),O_RDONLY|O_BINARY);if(fd<0)return;
        struct stat st;fstat(fd,&st);char*buf=new char[st.st_size+1];int total=0,n;
        while(total<st.st_size&&(n=read(fd,buf+total,st.st_size-total))>0)total+=n;
        buf[total]=0;close(fd);
        auto tw1=parse_array(buf,total,"AI_TGT_W1");auto tb1=parse_array(buf,total,"AI_TGT_B1");
        auto tw2=parse_array(buf,total,"AI_TGT_W2");auto tb2=parse_array(buf,total,"AI_TGT_B2");
        auto iw1=parse_array(buf,total,"AI_ITEM_W1");auto ib1=parse_array(buf,total,"AI_ITEM_B1");
        auto iw2=parse_array(buf,total,"AI_ITEM_W2");auto ib2=parse_array(buf,total,"AI_ITEM_B2");
        auto pw1=parse_array(buf,total,"AI_POST_W1");auto pb1=parse_array(buf,total,"AI_POST_B1");
        auto pw2=parse_array(buf,total,"AI_POST_W2");auto pb2=parse_array(buf,total,"AI_POST_B2");
        auto vw1=parse_array(buf,total,"AI_VAL_W1");auto vb1=parse_array(buf,total,"AI_VAL_B1");
        auto vw2=parse_array(buf,total,"AI_VAL_W2");auto vb2=parse_array(buf,total,"AI_VAL_B2");
        if(!tw1.empty()){
                copy(tw1.begin(),tw1.end(),net.target_net.W1.begin());copy(tb1.begin(),tb1.end(),net.target_net.b1.begin());
                copy(tw2.begin(),tw2.end(),net.target_net.W2.begin());copy(tb2.begin(),tb2.end(),net.target_net.b2.begin());
                copy(iw1.begin(),iw1.end(),net.item_net.W1.begin());copy(ib1.begin(),ib1.end(),net.item_net.b1.begin());
                copy(iw2.begin(),iw2.end(),net.item_net.W2.begin());copy(ib2.begin(),ib2.end(),net.item_net.b2.begin());
                copy(pw1.begin(),pw1.end(),net.post_net.W1.begin());copy(pb1.begin(),pb1.end(),net.post_net.b1.begin());
                copy(pw2.begin(),pw2.end(),net.post_net.W2.begin());copy(pb2.begin(),pb2.end(),net.post_net.b2.begin());
                // value_net may be absent in legacy .h files - leave random init if missing.
                if(!vw1.empty()){
                        copy(vw1.begin(),vw1.end(),net.value_net.W1.begin());copy(vb1.begin(),vb1.end(),net.value_net.b1.begin());
                        copy(vw2.begin(),vw2.end(),net.value_net.W2.begin());copy(vb2.begin(),vb2.end(),net.value_net.b2.begin());
                }
        }delete[]buf;
}
void write_all(int fd,const char*s){write(fd,s,strlen(s));}
void write_arr(int fd,const char*name,const vector<float>&v){
        char hdr[128];int hlen=snprintf(hdr,sizeof(hdr),"static const float %s[%d]={",name,(int)v.size());write(fd,hdr,hlen);
        for(size_t i=0;i<v.size();i++){if(i)write(fd,",",1);char num[32];int nlen=snprintf(num,sizeof(num),"%.6ff",v[i]);write(fd,num,nlen);}
        write(fd,"};\n",3);
}
void export_weights(AINet&net,const string&path){
        int fd=open(path.c_str(),O_WRONLY|O_CREAT|O_TRUNC|O_BINARY,0644);if(fd<0)return;
        write_all(fd,"// Self-play updated weights (with value_net)\n");
        write_arr(fd,"AI_TGT_W1",net.target_net.W1);write_arr(fd,"AI_TGT_B1",net.target_net.b1);
        write_arr(fd,"AI_TGT_W2",net.target_net.W2);write_arr(fd,"AI_TGT_B2",net.target_net.b2);write_all(fd,"\n");
        write_arr(fd,"AI_ITEM_W1",net.item_net.W1);write_arr(fd,"AI_ITEM_B1",net.item_net.b1);
        write_arr(fd,"AI_ITEM_W2",net.item_net.W2);write_arr(fd,"AI_ITEM_B2",net.item_net.b2);write_all(fd,"\n");
        write_arr(fd,"AI_POST_W1",net.post_net.W1);write_arr(fd,"AI_POST_B1",net.post_net.b1);
        write_arr(fd,"AI_POST_W2",net.post_net.W2);write_arr(fd,"AI_POST_B2",net.post_net.b2);write_all(fd,"\n");
        write_arr(fd,"AI_VAL_W1",net.value_net.W1);write_arr(fd,"AI_VAL_B1",net.value_net.b1);
        write_arr(fd,"AI_VAL_W2",net.value_net.W2);write_arr(fd,"AI_VAL_B2",net.value_net.b2);close(fd);
}

struct GameState{
        int n;vector<int>hp,ehp,fl,ed,re,ch,identity;vector<char>revealed;
        int turn=0;bool done=false;int winner=-1;
        GameState(int n,bool is_identity):n(n),hp(n,10),ehp(n),fl(n),ed(n),re(n),ch(n),identity(is_identity?n:0),revealed(is_identity?n:0){}
        bool alive(int i){return hp[i]+ehp[i]>0;}
        int alive_count(){int c=0;for(int i=0;i<n;i++)if(alive(i))c++;return c;}
        void deal_dmg(int target,int dmg,int killer,bool is_identity){
                bool was=alive(target);int actual=0;
                if(ehp[target]>=dmg){ehp[target]-=dmg;actual=dmg;}
                else{actual=ehp[target];dmg-=ehp[target];ehp[target]=0;int base=min(dmg,hp[target]);hp[target]-=base;actual+=base;}
                if(was&&!alive(target)){
                        if(killer>=0&&killer!=target){
                                if(is_identity){if(identity[target]==4){}else if(identity[target]==2&&identity[killer]==1){fl[killer]=ed[killer]=re[killer]=ch[killer]=0;}else{fl[killer]+=fl[target];ed[killer]+=ed[target];re[killer]+=re[target];ch[killer]+=ch[target];}}
                                else{fl[killer]+=fl[target];ed[killer]+=ed[target];re[killer]+=re[target];ch[killer]+=ch[target];}
                        }fl[target]=ed[target]=re[target]=ch[target]=0;
                }
        }
        bool check_end(bool is_identity){
                if(is_identity){bool zhu=false,fan=false,nei=false,zhong=false;for(int i=0;i<n;i++)if(alive(i)){if(identity[i]==1)zhu=true;else if(identity[i]==2)zhong=true;else if(identity[i]==3)nei=true;else if(identity[i]==4)fan=true;}if(!zhu){done=true;winner=2;return true;}if(!fan&&!nei){done=true;winner=1;return true;}if(!fan&&!zhong&&nei){done=true;winner=3;return true;}}
                else{int ac=alive_count();if(ac<=1){done=true;winner=-1;for(int i=0;i<n;i++)if(alive(i))winner=i;return true;}}
                if(turn>=200){done=true;if(is_identity)winner=0;else{int best=-1;winner=-1;for(int i=0;i<n;i++)if(hp[i]+ehp[i]>best){best=hp[i]+ehp[i];winner=i;}}return true;}return false;
        }
};
void assign_identities(GameState&state,mt19937&rng){int n=state.n,nz,nn,nf;if(n<=4){nz=nn=nf=1;}else if(n==5){nz=1;nn=1;nf=2;}else if(n==6){nz=2;nn=1;nf=2;}else if(n==7){nz=2;nn=1;nf=3;}else if(n==8){nz=2;nn=2;nf=3;}else if(n==9){nz=3;nn=1;nf=4;}else{nz=3;nn=2;nf=4;}vector<int>roles={1};for(int i=0;i<nz;i++)roles.push_back(2);for(int i=0;i<nn;i++)roles.push_back(3);for(int i=0;i<nf;i++)roles.push_back(4);shuffle(roles.begin(),roles.end(),rng);for(int i=0;i<n;i++)state.identity[i]=roles[i];for(int i=1;i<n;i++)if(state.identity[i]==1){swap(state.identity[0],state.identity[i]);break;}state.revealed[0]=1;state.hp[0]+=2;}
void extract_features(GameState&state,int my_idx,float*feat,int ran=0,int nhurt=0){
        feat[0]=state.n/10.0f;feat[1]=my_idx/10.0f;
        feat[2]=state.hp[my_idx]/10.0f;feat[3]=state.ehp[my_idx]/20.0f;
        feat[4]=state.fl[my_idx]/5.0f;feat[5]=state.ed[my_idx]/5.0f;
        feat[6]=state.re[my_idx]/5.0f;feat[7]=state.ch[my_idx]/5.0f;
        vector<int>oth;for(int j=0;j<state.n;j++)if(j!=my_idx&&state.alive(j))oth.push_back(j);
        bool is_identity=!state.identity.empty();
        if(is_identity){
                // Identity mode: identity-aware features for feat[8-13]
                int my_id=state.identity[my_idx];
                feat[8]=my_id/4.0f;  // my identity (0.25=zhu,0.5=zhong,0.75=nei,1.0=fan)
                bool zhu_alive=false;int zhu_hp_total=0;
                for(int k=0;k<state.n;k++)if(state.identity[k]==1&&state.alive(k)){zhu_alive=true;zhu_hp_total=state.hp[k]+state.ehp[k];}
                feat[9]=zhu_alive?1.0f:0.0f;   // zhu alive
                feat[10]=zhu_hp_total/12.0f;     // zhu total HP
                int ally=0,enemy=0;
                for(int k=0;k<state.n;k++)if(k!=my_idx&&state.alive(k)){
                        int kid=state.identity[k];
                        if(my_id==1){if(kid==2)ally++;else enemy++;}
                        else if(my_id==2){if(kid==1||kid==2)ally++;else enemy++;}
                        else if(my_id==3){enemy++;}
                        else{if(kid==4)ally++;else enemy++;}
                }
                feat[11]=ally/8.0f;feat[12]=enemy/8.0f;
                feat[13]=state.alive_count()/10.0f;
        }else{
                // Melee mode: aggregated opponent stats
                if(!oth.empty()){int sHP=0,sEHP=0,sfl=0,sed=0,sre=0,sch=0;
                        for(int j:oth){sHP+=state.hp[j];sEHP+=state.ehp[j];sfl+=state.fl[j];sed+=state.ed[j];sre+=state.re[j];sch+=state.ch[j];}
                        feat[8]=sHP/90.0f;feat[9]=sEHP/180.0f;feat[10]=sfl/50.0f;feat[11]=sed/50.0f;feat[12]=sre/50.0f;feat[13]=sch/50.0f;
                }else{for(int k=8;k<=13;k++)feat[k]=0;}
        }
        if(!oth.empty()){int mn=INT_MAX,mx=0;for(int j:oth){mn=min(mn,state.hp[j]);mx=max(mx,state.hp[j]);}feat[14]=mn/10.0f;feat[15]=mx/10.0f;}
        else{feat[14]=0;feat[15]=0;}
        feat[16]=state.turn/50.0f;feat[17]=ran/999999.0f;feat[18]=get_digits(ran)/6.0f;feat[19]=nhurt/20.0f;
}
mt19937 game_rng(42);

// ====== MLP-based value (replaces value_of_math) ======
// Evaluates V(state | ran=x, nhurt=h) using the player's value_net.
float eval_value_of(GameState&state,int my_idx,AINet&net,int x){
        int h=hurt(x);int d=get_digits(x);if(d==5)h<<=1;
        float feat[IN_DIM];extract_features(state,my_idx,feat,x,h);
        float v;net.value_net.forward(feat,&v,IN_DIM,NUM_VALUE_OUT);
        return v;
}
// Find best edit (pos,delta) by maximising value_net output. Replaces eval_edit_best.
pair<int,int>eval_edit_best(GameState&state,int my_idx,AINet&net,int x){
        int len=get_digits(x);if(len==0)return{0,1};
        float best=eval_value_of(state,my_idx,net,x);int bp=0,bd=1;
        for(int pos=0;pos<len;pos++)for(int dl=-1;dl<=1;dl+=2){
                int nv=edit_num(x,pos,dl);float v=eval_value_of(state,my_idx,net,nv);
                if(v>best){best=v;bp=pos;bd=dl;}
        }
        return{bp,bd};
}
// MLP-based change-target selection: pick alive opponent k that maximises V(state' | k damaged by nhurt).
int choose_change_target(GameState&state,int my_idx,AINet&net,int ran,int nhurt){
        int best=-1;float bestV=-1e30f;
        for(int k=0;k<state.n;k++){
                if(k==my_idx||!state.alive(k))continue;
                // Simulate damage to k
                GameState s2=state;
                s2.deal_dmg(k,nhurt,my_idx,state.identity.size()>0);
                float feat[IN_DIM];extract_features(s2,my_idx,feat,ran,nhurt);
                float v;net.value_net.forward(feat,&v,IN_DIM,NUM_VALUE_OUT);
                if(v>bestV){bestV=v;best=k;}
        }
        return best;
}

int choose_target(GameState&state,int my_idx,AINet&net,float eps,bool is_identity){
        vector<int>cand;for(int j=0;j<state.n;j++)if(j!=my_idx&&state.alive(j))cand.push_back(j);
        if(cand.empty())return -1;
        uniform_real_distribution<float>ud(0,1);
        if(ud(game_rng)<eps)return cand[game_rng()%cand.size()];
        float feat[IN_DIM];extract_features(state,my_idx,feat);
        float logits[NUM_TARGETS];net.target_net.forward(feat,logits,IN_DIM,NUM_TARGETS);
        int best=cand[0];float bl=-1e30f;
        for(int j:cand)if(logits[j]>bl){bl=logits[j];best=j;}
        return best;
}
void simulate_turn(GameState&state,int my_idx,int&target,AINet&net,float eps,bool is_identity){
        if(state.done||!state.alive(my_idx))return;
        if(target<0||!state.alive(target)){for(int j=0;j<state.n;j++)if(j!=my_idx&&state.alive(j)){target=j;break;}}
        int ran=game_rng()%(RNG_MAX+1);
        int nhurt=hurt(ran);int digits=get_digits(ran);if(digits==5)nhurt<<=1;
        uniform_real_distribution<float>ud(0,1);

        // === Value-net-driven item decisions (replaces item_net threshold) ===
        // Flip: compare V(flip(ran)) vs V(ran)
        if(state.fl[my_idx]>0){
                if(ud(game_rng)<eps){if(ud(game_rng)<0.5f){state.fl[my_idx]--;ran=flip_num(ran);}}
                else{int flipped=flip_num(ran);if(eval_value_of(state,my_idx,net,flipped)>eval_value_of(state,my_idx,net,ran)){state.fl[my_idx]--;ran=flipped;}}
        }
        // Edit: find best edit, use if value improves
        if(state.ed[my_idx]>0){
                if(ud(game_rng)<eps){int len=get_digits(ran);if(len>0){int pos=game_rng()%len;int dl=(game_rng()%2)*2-1;state.ed[my_idx]--;ran=edit_num(ran,pos,dl);}}
                else{auto[ep,ed]=eval_edit_best(state,my_idx,net,ran);int nv=edit_num(ran,ep,ed);if(eval_value_of(state,my_idx,net,nv)>eval_value_of(state,my_idx,net,ran)){state.ed[my_idx]--;ran=nv;}}
        }
        // Reroll: compare expected V of reroll vs current V
        if(state.re[my_idx]>0){
                if(ud(game_rng)<eps){if(ud(game_rng)<0.5f){state.re[my_idx]--;ran=game_rng()%(RNG_MAX+1);}}
                else{float cur_v=eval_value_of(state,my_idx,net,ran);float sum_v=0;for(int t=0;t<3;t++){sum_v+=eval_value_of(state,my_idx,net,game_rng()%(RNG_MAX+1));}if(sum_v/3.0f>cur_v){state.re[my_idx]--;ran=game_rng()%(RNG_MAX+1);}}
        }
        // Change: pick best target via value_net
        if(state.ch[my_idx]>0){
                if(ud(game_rng)<eps){vector<int>cand;for(int k=0;k<state.n;k++)if(k!=my_idx&&state.alive(k))cand.push_back(k);if(!cand.empty()){int new_t=cand[game_rng()%cand.size()];if(new_t!=target){state.ch[my_idx]--;target=new_t;}}}
                else{int new_t=choose_change_target(state,my_idx,net,ran,nhurt);if(new_t>=0&&new_t!=target){state.ch[my_idx]--;target=new_t;}}
        }

        // Recompute derived values after item usage
        int nflip=flip_bonus(ran),nedit=edit_bonus(ran),nreroll=reroll_bonus(ran),nchange=change_bonus(ran);
        nhurt=hurt(ran);digits=get_digits(ran);if(digits==5)nhurt<<=1;

        // Post-roll item choice
        if(digits>=1&&digits<=4){
                float feat[IN_DIM];extract_features(state,my_idx,feat,ran,nhurt);
                float pp[NUM_ITEM_OUT];net.post_net.forward(feat,pp,IN_DIM,NUM_ITEM_OUT);
                int r;if(ud(game_rng)<eps)r=game_rng()%5;else{r=0;for(int i=1;i<4;i++)if(pp[i]>pp[r])r=i;r++;}
                if(r==1)state.fl[my_idx]++;else if(r==2)state.ed[my_idx]++;else if(r==3)state.re[my_idx]++;else if(r==4)state.ch[my_idx]++;
        }
        {int temp=ran;int dig[10]={};bool alldiff=true;while(temp>0){if(dig[temp%10]++)alldiff=false;temp/=10;}if(alldiff){int heal=min(1,10-state.hp[my_idx]);if(heal>0)state.hp[my_idx]+=heal;}}
        if(nhurt>0)state.deal_dmg(target,nhurt,my_idx,is_identity);
        else if(digits>=5&&target!=my_idx)state.deal_dmg(my_idx,1,-1,is_identity);
        state.fl[my_idx]+=nflip;state.ed[my_idx]+=nedit;state.re[my_idx]+=nreroll;state.ch[my_idx]+=nchange;
        state.turn++;state.check_end(is_identity);
}

// ====== Training: target_net (CE) + value_net (MC BCE) ======
void train_target_batch(AINet&net,vector<vector<float>>&X,vector<int>&y,vector<float>&W,int epochs,float lr){
        int N=X.size();if(N==0)return;mt19937 rng(12345);
        for(int ep=0;ep<epochs;ep++){
                vector<int>perm(N);iota(perm.begin(),perm.end(),0);shuffle(perm.begin(),perm.end(),rng);
                constexpr int BS=64;
                for(int i=0;i<N;i+=BS){
                        int sz=min(BS,N-i);
                        vector<float>gW1(IN_DIM*HID_DIM,0),gb1(HID_DIM,0),gW2(HID_DIM*NUM_TARGETS,0),gb2(NUM_TARGETS,0);
                        for(int k=0;k<sz;k++){
                                int idx=perm[i+k];float feat[IN_DIM];copy(X[idx].begin(),X[idx].end(),feat);
                                float logits[NUM_TARGETS];net.target_net.forward(feat,logits,IN_DIM,NUM_TARGETS);
                                float mx=*max_element(logits,logits+NUM_TARGETS),sum=0,probs[NUM_TARGETS];
                                for(int j=0;j<NUM_TARGETS;j++){probs[j]=expf(logits[j]-mx);sum+=probs[j];}
                                for(int j=0;j<NUM_TARGETS;j++)probs[j]/=sum;
                                float dz2[NUM_TARGETS];
                                for(int j=0;j<NUM_TARGETS;j++){dz2[j]=probs[j];if(j==y[idx])dz2[j]-=1;dz2[j]*=W[idx]/sz;}
                                for(int m=0;m<NUM_TARGETS;m++){gb2[m]+=dz2[m];for(int j=0;j<HID_DIM;j++)gW2[j*NUM_TARGETS+m]+=net.target_net.a1_cache[j]*dz2[m];}
                                float da1[HID_DIM];for(int j=0;j<HID_DIM;j++){da1[j]=0;for(int m=0;m<NUM_TARGETS;m++)da1[j]+=dz2[m]*net.target_net.W2[j*NUM_TARGETS+m];}
                                float dz1[HID_DIM];for(int j=0;j<HID_DIM;j++)dz1[j]=da1[j]*(net.target_net.z1_cache[j]>0?1:0);
                                for(int j=0;j<HID_DIM;j++){gb1[j]+=dz1[j];for(int k2=0;k2<IN_DIM;k2++)gW1[k2*HID_DIM+j]+=feat[k2]*dz1[j];}
                        }
                        for(int j=0;j<HID_DIM*NUM_TARGETS;j++)net.target_net.W2[j]-=lr*gW2[j]/sz;
                        for(int j=0;j<NUM_TARGETS;j++)net.target_net.b2[j]-=lr*gb2[j]/sz;
                        for(int j=0;j<IN_DIM*HID_DIM;j++)net.target_net.W1[j]-=lr*gW1[j]/sz;
                        for(int j=0;j<HID_DIM;j++)net.target_net.b1[j]-=lr*gb1[j]/sz;
                }
        }
}
// Monte-Carlo value training: target = final outcome (1.0 win / 0.0 lose), BCE loss.
void train_value_batch(AINet&net,vector<vector<float>>&X,vector<float>&y,int epochs,float lr){
        int N=X.size();if(N==0)return;mt19937 rng(54321);
        for(int ep=0;ep<epochs;ep++){
                vector<int>perm(N);iota(perm.begin(),perm.end(),0);shuffle(perm.begin(),perm.end(),rng);
                constexpr int BS=64;
                for(int i=0;i<N;i+=BS){
                        int sz=min(BS,N-i);
                        vector<float>gW1(IN_DIM*HID_DIM,0),gb1(HID_DIM,0),gW2(HID_DIM*NUM_VALUE_OUT,0),gb2(NUM_VALUE_OUT,0);
                        for(int k=0;k<sz;k++){
                                int idx=perm[i+k];float feat[IN_DIM];copy(X[idx].begin(),X[idx].end(),feat);
                                float v;net.value_net.forward(feat,&v,IN_DIM,NUM_VALUE_OUT);
                                // BCE gradient: dL/dz2 = v - y
                                float dz2=(v-y[idx])/sz;
                                gb2[0]+=dz2;
                                for(int j=0;j<HID_DIM;j++)gW2[j*NUM_VALUE_OUT]+=net.value_net.a1_cache[j]*dz2;
                                float da1[HID_DIM];for(int j=0;j<HID_DIM;j++)da1[j]=dz2*net.value_net.W2[j*NUM_VALUE_OUT];
                                float dz1[HID_DIM];for(int j=0;j<HID_DIM;j++)dz1[j]=da1[j]*(net.value_net.z1_cache[j]>0?1:0);
                                for(int j=0;j<HID_DIM;j++){gb1[j]+=dz1[j];for(int k2=0;k2<IN_DIM;k2++)gW1[k2*HID_DIM+j]+=feat[k2]*dz1[j];}
                        }
                        for(int j=0;j<HID_DIM*NUM_VALUE_OUT;j++)net.value_net.W2[j]-=lr*gW2[j]/sz;
                        for(int j=0;j<NUM_VALUE_OUT;j++)net.value_net.b2[j]-=lr*gb2[j]/sz;
                        for(int j=0;j<IN_DIM*HID_DIM;j++)net.value_net.W1[j]-=lr*gW1[j]/sz;
                        for(int j=0;j<HID_DIM;j++)net.value_net.b1[j]-=lr*gb1[j]/sz;
                }
        }
}

// ====== Post-net training (CE): label = best item to gain ======
void train_post_batch(AINet&net,vector<vector<float>>&X,vector<int>&Y,int epochs,float lr){
        int N=X.size();if(N==0)return;mt19937 rng(88888);
        for(int ep=0;ep<epochs;ep++){
                vector<int>perm(N);iota(perm.begin(),perm.end(),0);shuffle(perm.begin(),perm.end(),rng);
                constexpr int BS=64;
                for(int i=0;i<N;i+=BS){
                        int sz=min(BS,N-i);
                        vector<float>gW1(IN_DIM*HID_DIM,0),gb1(HID_DIM,0),gW2(HID_DIM*NUM_ITEM_OUT,0),gb2(NUM_ITEM_OUT,0);
                        for(int k=0;k<sz;k++){
                                int idx=perm[i+k];float feat[IN_DIM];copy(X[idx].begin(),X[idx].end(),feat);
                                float p[NUM_ITEM_OUT];net.post_net.forward(feat,p,IN_DIM,NUM_ITEM_OUT);
                                float mx=*max_element(p,p+NUM_ITEM_OUT),sum=0,probs[NUM_ITEM_OUT];
                                for(int j=0;j<NUM_ITEM_OUT;j++){probs[j]=expf(p[j]-mx);sum+=probs[j];}
                                for(int j=0;j<NUM_ITEM_OUT;j++)probs[j]/=sum;
                                float dz2[NUM_ITEM_OUT];
                                for(int j=0;j<NUM_ITEM_OUT;j++){dz2[j]=probs[j];if(j==Y[idx])dz2[j]-=1;dz2[j]/=sz;}
                                for(int m=0;m<NUM_ITEM_OUT;m++){gb2[m]+=dz2[m];for(int j=0;j<HID_DIM;j++)gW2[j*NUM_ITEM_OUT+m]+=net.post_net.a1_cache[j]*dz2[m];}
                                float da1[HID_DIM];for(int j=0;j<HID_DIM;j++){da1[j]=0;for(int m=0;m<NUM_ITEM_OUT;m++)da1[j]+=dz2[m]*net.post_net.W2[j*NUM_ITEM_OUT+m];}
                                float dz1[HID_DIM];for(int j=0;j<HID_DIM;j++)dz1[j]=da1[j]*(net.post_net.z1_cache[j]>0?1:0);
                                for(int j=0;j<HID_DIM;j++){gb1[j]+=dz1[j];for(int k2=0;k2<IN_DIM;k2++)gW1[k2*HID_DIM+j]+=feat[k2]*dz1[j];}
                        }
                        for(int j=0;j<HID_DIM*NUM_ITEM_OUT;j++)net.post_net.W2[j]-=lr*gW2[j]/sz;
                        for(int j=0;j<NUM_ITEM_OUT;j++)net.post_net.b2[j]-=lr*gb2[j]/sz;
                        for(int j=0;j<IN_DIM*HID_DIM;j++)net.post_net.W1[j]-=lr*gW1[j]/sz;
                        for(int j=0;j<HID_DIM;j++)net.post_net.b1[j]-=lr*gb1[j]/sz;
                }
        }
}

signed main(int argc,char**argv){
        _setmode(0,_O_BINARY);_setmode(1,_O_BINARY);
        setlocale(LC_ALL,"C");init_tables();
        bool worker_mode=false;int num_iter=5,games=100,epochs=4;float eps=0.15f;int mode=1;
        string bin_files[5];for(int i=0;i<5;i++)bin_files[i]=BIN_FILES[i];
        for(int i=1;i<argc;i++){string arg=argv[i];
                auto parse=[&](const string&key)->string{if(arg.find(key+"=")==0)return arg.substr(key.size()+1);if(arg==key&&i+1<argc)return argv[++i];return"";};
                string v;if((v=parse("--iterations")).size())num_iter=stoi(v);
                if((v=parse("--games")).size())games=stoi(v);if((v=parse("--epochs")).size())epochs=stoi(v);
                if((v=parse("--epsilon")).size())eps=stof(v);if((v=parse("--mode")).size())mode=stoi(v);
                if(arg=="--worker")worker_mode=true;
                if((v=parse("--bin_melee")).size())bin_files[0]=v;if((v=parse("--bin_zhu")).size())bin_files[1]=v;
                if((v=parse("--bin_zhong")).size())bin_files[2]=v;if((v=parse("--bin_nei")).size())bin_files[3]=v;
                if((v=parse("--bin_fan")).size())bin_files[4]=v;
        }
        if(worker_mode){
                // IMPORTANT: AINet must be constructed with a seed so the MLP vectors are
                // sized correctly (IN_DIM*HID_DIM etc). Default-constructed AINet has empty
                // vectors, which would make load_from_ptr a no-op and forward() would crash.
                AINet nets[5];
                for(int id=1;id<=4;id++)nets[id]=AINet(100u+id);
                // Read-all helper: pipe reads can return short, so loop until we have all bytes.
                auto read_all=[&](void*buf,size_t want)->ssize_t{
                        size_t got=0;
                        while(got<want){
                                ssize_t n=read(0,(char*)buf+got,want-got);
                                if(n<=0)return got==0?n:(ssize_t)got;
                                got+=(size_t)n;
                        }
                        return (ssize_t)got;
                };
                while(true){
                        int cmd;ssize_t r=read_all(&cmd,sizeof(int));if(r<=0)break;
                        if(cmd==-1)break;
                        if(cmd==1){
                                // cmd==1: melee training, read 1 set of weights (DIM floats)
                                static vector<float>w_buf1(DIM);
                                r=read_all(w_buf1.data(),(size_t)DIM*sizeof(float));if(r<=0)break;
                                nets[0]=AINet(42u);
                                float*ptr1=w_buf1.data();
                                nets[0].load_from_ptr(ptr1);
                                double total_score=0;int eval_count=0;
                                for(int g=0;g<100;g++){
                                        int n=2+game_rng()%8;
                                        GameState state(n,false);
                                        while(!state.done&&state.turn<200){
                                                vector<int>order;for(int i=0;i<n;i++)if(state.alive(i))order.push_back(i);
                                                if(order.empty())break;
                                                for(int my_idx:order){
                                                        if(!state.alive(my_idx))continue;
                                                        int target=choose_target(state,my_idx,nets[0],0.05f,false);
                                                        if(target<0)continue;
                                                        simulate_turn(state,my_idx,target,nets[0],0.05f,false);
                                                        if(state.done)break;
                                                }
                                        }
                                        for(int i=0;i<state.n;i++){
                                                float s=0;
                                                if(state.alive(i))s+=30.0f;
                                                s+=(state.hp[i]+state.ehp[i])*1.0f;
                                                s+=(state.fl[i]+state.ed[i]+state.re[i]+state.ch[i])*1.0f;
                                                if(state.winner==i)s+=80.0f;
                                                total_score+=s;eval_count++;
                                        }
                                }
                                float score=eval_count>0?(float)(total_score/eval_count):0.0f;
                                write(1,&score,sizeof(float));
                                continue;
                        }
                        // cmd==2: joint identity training, read 4 identity weights (DIM*4 floats)
                        static vector<float>w_buf(DIM*4);  // static to avoid 160KB stack frame
                        r=read_all(w_buf.data(),(size_t)DIM*4*sizeof(float));if(r<=0)break;
                        float*p=w_buf.data();
                        for(int id=1;id<=4;id++)nets[id].load_from_ptr(p);

                        double total_score[5]={0};int eval_count[5]={0};
                        for(int g=0;g<100;g++){
                                int n=4+game_rng()%6;
                                GameState state(n,true);assign_identities(state,game_rng);
                                while(!state.done&&state.turn<200){
                                        vector<int>order;for(int i=0;i<n;i++)if(state.alive(i))order.push_back(i);
                                        if(order.empty())break;
                                        for(int my_idx:order){
                                                if(!state.alive(my_idx))continue;
                                                int net_id=state.identity[my_idx];
                                                int target=choose_target(state,my_idx,nets[net_id],0.05f,true);
                                                if(target<0)continue;
                                                simulate_turn(state,my_idx,target,nets[net_id],0.05f,true);
                                                if(state.done)break;
                                        }
                                }
                                for(int i=0;i<state.n;i++){
                                        int net_id=state.identity[i];
                                        float s=0;
                                        // 基础分: 存活+HP (始终为正,提供持续梯度)
                                        if(net_id==1||net_id==2){
                                                // 主忠阵营: 命运绑定,以主公状态为基准
                                                bool zhu_alive=false;int zhu_hp=0;
                                                for(int k=0;k<state.n;k++)if(state.identity[k]==1){zhu_alive=state.alive(k);zhu_hp=state.hp[k]+state.ehp[k];break;}
                                                if(zhu_alive)s+=30.0f;
                                                s+=zhu_hp*1.5f;  // 主公HP直接奖励忠臣(强化保护动机)
                                                if(zhu_alive&&state.alive(i))s+=10.0f;  // 忠臣自己也活着额外加分
                                        }else{
                                                if(state.alive(i))s+=30.0f;
                                                s+=(state.hp[i]+state.ehp[i])*1.0f;
                                        }
                                        // 道具持有
                                        s+=(state.fl[i]+state.ed[i]+state.re[i]+state.ch[i])*1.0f;
                                        // 阵营胜负加成 (叠加在基础分之上)
                                        if(state.winner==1&&net_id<=2)s+=80.0f;        // 主忠胜
                                        else if(state.winner==2&&net_id==4)s+=40.0f;   // 反贼胜
                                        else if(state.winner==3&&net_id==3)s+=60.0f;   // 内奸胜
                                        total_score[net_id]+=s;eval_count[net_id]++;
                                }
                        }
                        float scores[4];
                        for(int id=1;id<=4;id++)scores[id-1]=eval_count[id]>0?(float)(total_score[id]/eval_count[id]):0.0f;
                        write(1,scores,4*sizeof(float));
                }
                return 0;
        }
        bool is_identity=(mode==2);
        AINet nets[5];unsigned seeds[]={0,100,200,300,400};
        if(is_identity){
                for(int id=1;id<=4;id++){nets[id]=AINet(seeds[id]);
                        if(!load_bin(bin_files[id],nets[id])){string h=bin_files[id];size_t p=h.find(".bin");if(p!=string::npos)h.replace(p,4,".h");load_weights(nets[id],h);}
                }
        }else{nets[0]=AINet(42);if(!load_bin(bin_files[0],nets[0]))load_weights(nets[0],H_FILES[0]);}
        for(int iter=0;iter<num_iter;iter++){
                float cur_eps=eps*pow(0.95f,iter);
                {char b[128];int l=snprintf(b,sizeof(b),"\n=== %s self-play %d/%d (eps=%.4f) ===\n",is_identity?"Identity":"Melee",iter+1,num_iter,cur_eps);write(1,b,l);}
                vector<vector<float>>X[5];vector<int>Y[5];vector<float>Wt[5];
                // For value_net MC training: record (features, my_idx, net_id) per turn.
                struct ValueSample{vector<float>feat;float target;};
                vector<ValueSample>Vs[5];
                // Post-net training samples
                vector<vector<float>>PX[5];vector<int>PY[5];
                for(int g=0;g<games;g++){
                        int n=is_identity?(4+game_rng()%6):(2+game_rng()%8);
                        GameState state(n,is_identity);if(is_identity)assign_identities(state,game_rng);
                        // Per-game sample collection: lists of (features, my_idx, net_id) for each turn.
                        vector<tuple<vector<float>,int,int>>samples_this_game;
                        while(!state.done&&state.turn<200){
                                vector<int>order;for(int i=0;i<n;i++)if(state.alive(i))order.push_back(i);
                                if(order.empty())break;
                                for(int my_idx:order){
                                        if(!state.alive(my_idx))continue;
                                        int net_id=is_identity?state.identity[my_idx]:0;
                                        int target=choose_target(state,my_idx,nets[net_id],cur_eps,is_identity);
                                        if(target<0)continue;
                                        float feat[IN_DIM];extract_features(state,my_idx,feat);
                                        X[net_id].push_back(vector<float>(feat,feat+IN_DIM));Y[net_id].push_back(target);
                                        // Save a pre-turn snapshot for value training: features captured at action time
                                        // (no ran/nhurt yet, but we'll record post-roll features inside simulate_turn).
                                        bool my_win=false;
                                        if(is_identity){if(state.winner==1&&net_id<=2)my_win=true;else if(state.winner==2&&net_id==4)my_win=true;else if(state.winner==3&&net_id==3)my_win=true;}
                                        else my_win=(my_idx==state.winner);
                                        Wt[net_id].push_back(my_win?2.0f:1.0f);
                                        simulate_turn(state,my_idx,target,nets[net_id],cur_eps,is_identity);
                                        // After simulate_turn, capture value-target sample (post-roll features).
                                        // We approximate the post-roll features by re-extracting with ran=0 (state has advanced).
                                        // Better: record inside simulate_turn. For simplicity here, just record pre-turn state.
                                        float vfeat[IN_DIM];extract_features(state,my_idx,vfeat);
                                        samples_this_game.push_back({vector<float>(vfeat,vfeat+IN_DIM),my_idx,net_id});
                                        // Post-net training: collect features + best item label (value-net based)
                                        {
                                                float pfeat[IN_DIM];extract_features(state,my_idx,pfeat);
                                                float po[NUM_ITEM_OUT];nets[net_id].post_net.forward(pfeat,po,IN_DIM,NUM_ITEM_OUT);
                                                int best_item=0;for(int i=1;i<4;i++)if(po[i]>po[best_item])best_item=i;
                                                PX[net_id].push_back(vector<float>(pfeat,pfeat+IN_DIM));
                                                PY[net_id].push_back(best_item);
                                        }
                                        if(state.done)break;
                                }
                        }
                        // After game ends, compute per-player outcome and push to Vs[net_id].
                        for(auto&[f,mi,nid]:samples_this_game){
                                bool win=false;
                                if(is_identity){int my_id=state.identity[mi];
                                        if(state.winner==1&&my_id<=2)win=true;else if(state.winner==2&&my_id==4)win=true;else if(state.winner==3&&my_id==3)win=true;
                                }else win=(mi==state.winner);
                                Vs[nid].push_back({f,win?1.0f:0.0f});
                        }
                }
                int max_id=is_identity?4:0;
                for(int id=(is_identity?1:0);id<=max_id;id++){
                        if(is_identity){char b[64];int l=snprintf(b,sizeof(b),"  %s: %d samples (value: %d)\n",ROLE_NAMES[id],(int)X[id].size(),(int)Vs[id].size());write(1,b,l);}
                        else{char b[64];int l=snprintf(b,sizeof(b),"  Melee: %d samples (value: %d)\n",(int)X[0].size(),(int)Vs[0].size());write(1,b,l);}
                        if(!X[id].empty())train_target_batch(nets[id],X[id],Y[id],Wt[id],epochs,0.02f);
                        if(!Vs[id].empty()){
                                vector<vector<float>>VX;vector<float>VY;
                                for(auto&s:Vs[id]){VX.push_back(s.feat);VY.push_back(s.target);}
                                train_value_batch(nets[id],VX,VY,epochs,0.01f);
                        }
                        if(!PX[id].empty())train_post_batch(nets[id],PX[id],PY[id],epochs,0.01f);
                }
                if(is_identity){for(int id=1;id<=4;id++){export_weights(nets[id],H_FILES[id]);save_bin(BIN_FILES[id],nets[id]);}}
                else{export_weights(nets[0],H_FILES[0]);save_bin(BIN_FILES[0],nets[0]);}
                {char b[64];int l=snprintf(b,sizeof(b),"  Iteration %d complete\n",iter+1);write(1,b,l);}
        }
        write(1,"\nSelf-play training complete!\n",29);
        return 0;
}
