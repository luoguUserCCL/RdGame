// AI module - Pure MLP, no rules
// 5 MLPs: melee (乱斗) + 4 identity (主公/忠臣/内奸/反贼)
// Each MLP: target(20->99->10) + item(20->99->4) + post(20->99->4) + value(20->99->1)
//   - target : choose attack target (softmax logits over 10 seats)
//   - item   : decide whether to use flip / edit / reroll / change (sigmoid)
//   - post   : choose post-roll reward item (1..4)
//   - value  : V(state) - replaces value_of_math heuristic, used in getBestEdit & change-target selection
// Total params per MLP: ~10k
// All networks share the SAME 20-dim input feature (matches self_play.cpp)
// NO RULE-BASED LOGIC whatsoever

// Weight macros for each mode/identity
// Each weight file defines: AI_TGT_W1/B1/W2/B2, AI_ITEM_W1/B1/W2/B2,
//                           AI_POST_W1/B1/W2/B2, AI_VAL_W1/B1/W2/B2
// We use namespaces to avoid name collisions

// ===== MELEE =====
#define AI_TGT_W1  MELEE_TGT_W1
#define AI_TGT_B1   MELEE_TGT_B1
#define AI_TGT_W2  MELEE_TGT_W2
#define AI_TGT_B2   MELEE_TGT_B2
#define AI_ITEM_W1 MELEE_ITEM_W1
#define AI_ITEM_B1  MELEE_ITEM_B1
#define AI_ITEM_W2 MELEE_ITEM_W2
#define AI_ITEM_B2  MELEE_ITEM_B2
#define AI_POST_W1 MELEE_POST_W1
#define AI_POST_B1  MELEE_POST_B1
#define AI_POST_W2 MELEE_POST_W2
#define AI_POST_B2  MELEE_POST_B2
#define AI_VAL_W1  MELEE_VAL_W1
#define AI_VAL_B1   MELEE_VAL_B1
#define AI_VAL_W2  MELEE_VAL_W2
#define AI_VAL_B2   MELEE_VAL_B2
#include "weights_melee.h"
#undef AI_TGT_W1
#undef AI_TGT_B1
#undef AI_TGT_W2
#undef AI_TGT_B2
#undef AI_ITEM_W1
#undef AI_ITEM_B1
#undef AI_ITEM_W2
#undef AI_ITEM_B2
#undef AI_POST_W1
#undef AI_POST_B1
#undef AI_POST_W2
#undef AI_POST_B2
#undef AI_VAL_W1
#undef AI_VAL_B1
#undef AI_VAL_W2
#undef AI_VAL_B2

// ===== ZHU =====
#define AI_TGT_W1  ZHU_TGT_W1
#define AI_TGT_B1   ZHU_TGT_B1
#define AI_TGT_W2  ZHU_TGT_W2
#define AI_TGT_B2   ZHU_TGT_B2
#define AI_ITEM_W1 ZHU_ITEM_W1
#define AI_ITEM_B1  ZHU_ITEM_B1
#define AI_ITEM_W2 ZHU_ITEM_W2
#define AI_ITEM_B2  ZHU_ITEM_B2
#define AI_POST_W1 ZHU_POST_W1
#define AI_POST_B1  ZHU_POST_B1
#define AI_POST_W2 ZHU_POST_W2
#define AI_POST_B2  ZHU_POST_B2
#define AI_VAL_W1  ZHU_VAL_W1
#define AI_VAL_B1   ZHU_VAL_B1
#define AI_VAL_W2  ZHU_VAL_W2
#define AI_VAL_B2   ZHU_VAL_B2
#include "weights_zhu.h"
#undef AI_TGT_W1
#undef AI_TGT_B1
#undef AI_TGT_W2
#undef AI_TGT_B2
#undef AI_ITEM_W1
#undef AI_ITEM_B1
#undef AI_ITEM_W2
#undef AI_ITEM_B2
#undef AI_POST_W1
#undef AI_POST_B1
#undef AI_POST_W2
#undef AI_POST_B2
#undef AI_VAL_W1
#undef AI_VAL_B1
#undef AI_VAL_W2
#undef AI_VAL_B2

// ===== ZHONG =====
#define AI_TGT_W1  ZHONG_TGT_W1
#define AI_TGT_B1   ZHONG_TGT_B1
#define AI_TGT_W2  ZHONG_TGT_W2
#define AI_TGT_B2   ZHONG_TGT_B2
#define AI_ITEM_W1 ZHONG_ITEM_W1
#define AI_ITEM_B1  ZHONG_ITEM_B1
#define AI_ITEM_W2 ZHONG_ITEM_W2
#define AI_ITEM_B2  ZHONG_ITEM_B2
#define AI_POST_W1 ZHONG_POST_W1
#define AI_POST_B1  ZHONG_POST_B1
#define AI_POST_W2 ZHONG_POST_W2
#define AI_POST_B2  ZHONG_POST_B2
#define AI_VAL_W1  ZHONG_VAL_W1
#define AI_VAL_B1   ZHONG_VAL_B1
#define AI_VAL_W2  ZHONG_VAL_W2
#define AI_VAL_B2   ZHONG_VAL_B2
#include "weights_zhong.h"
#undef AI_TGT_W1
#undef AI_TGT_B1
#undef AI_TGT_W2
#undef AI_TGT_B2
#undef AI_ITEM_W1
#undef AI_ITEM_B1
#undef AI_ITEM_W2
#undef AI_ITEM_B2
#undef AI_POST_W1
#undef AI_POST_B1
#undef AI_POST_W2
#undef AI_POST_B2
#undef AI_VAL_W1
#undef AI_VAL_B1
#undef AI_VAL_W2
#undef AI_VAL_B2

// ===== NEI =====
#define AI_TGT_W1  NEI_TGT_W1
#define AI_TGT_B1   NEI_TGT_B1
#define AI_TGT_W2  NEI_TGT_W2
#define AI_TGT_B2   NEI_TGT_B2
#define AI_ITEM_W1 NEI_ITEM_W1
#define AI_ITEM_B1  NEI_ITEM_B1
#define AI_ITEM_W2 NEI_ITEM_W2
#define AI_ITEM_B2  NEI_ITEM_B2
#define AI_POST_W1 NEI_POST_W1
#define AI_POST_B1  NEI_POST_B1
#define AI_POST_W2 NEI_POST_W2
#define AI_POST_B2  NEI_POST_B2
#define AI_VAL_W1  NEI_VAL_W1
#define AI_VAL_B1   NEI_VAL_B1
#define AI_VAL_W2  NEI_VAL_W2
#define AI_VAL_B2   NEI_VAL_B2
#include "weights_nei.h"
#undef AI_TGT_W1
#undef AI_TGT_B1
#undef AI_TGT_W2
#undef AI_TGT_B2
#undef AI_ITEM_W1
#undef AI_ITEM_B1
#undef AI_ITEM_W2
#undef AI_ITEM_B2
#undef AI_POST_W1
#undef AI_POST_B1
#undef AI_POST_W2
#undef AI_POST_B2
#undef AI_VAL_W1
#undef AI_VAL_B1
#undef AI_VAL_W2
#undef AI_VAL_B2

// ===== FAN =====
#define AI_TGT_W1  FAN_TGT_W1
#define AI_TGT_B1   FAN_TGT_B1
#define AI_TGT_W2  FAN_TGT_W2
#define AI_TGT_B2   FAN_TGT_B2
#define AI_ITEM_W1 FAN_ITEM_W1
#define AI_ITEM_B1  FAN_ITEM_B1
#define AI_ITEM_W2 FAN_ITEM_W2
#define AI_ITEM_B2  FAN_ITEM_B2
#define AI_POST_W1 FAN_POST_W1
#define AI_POST_B1  FAN_POST_B1
#define AI_POST_W2 FAN_POST_W2
#define AI_POST_B2  FAN_POST_B2
#define AI_VAL_W1  FAN_VAL_W1
#define AI_VAL_B1   FAN_VAL_B1
#define AI_VAL_W2  FAN_VAL_W2
#define AI_VAL_B2   FAN_VAL_B2
#include "weights_fan.h"
#undef AI_TGT_W1
#undef AI_TGT_B1
#undef AI_TGT_W2
#undef AI_TGT_B2
#undef AI_ITEM_W1
#undef AI_ITEM_B1
#undef AI_ITEM_W2
#undef AI_ITEM_B2
#undef AI_POST_W1
#undef AI_POST_B1
#undef AI_POST_W2
#undef AI_POST_B2
#undef AI_VAL_W1
#undef AI_VAL_B1
#undef AI_VAL_W2
#undef AI_VAL_B2

namespace AI{
        // Standardised feature dimension - matches self_play.cpp exactly
        constexpr int IN_DIM   = 20;
        constexpr int HID_DIM  = 99;
        constexpr int N_TARGET = 10;
        constexpr int N_ITEM   = 4;
        constexpr int N_VALUE  = 1;

        inline float reluF(float x){return x>0?x:0;}
        inline float sigF(float x){return 1.0f/(1.0f+expf(-x));}

        // Generic forward: in_dim -> HID_DIM -> out_dim
        // If out_dim<=4 we apply sigmoid (binary decisions / value), else raw logits (target).
        void forward(const float*in,const float*W1,const float*b1,const float*W2,const float*b2,float*out,int in_dim,int out_dim){
                float h[HID_DIM];
                for(int i=0;i<HID_DIM;i++){
                        float s=b1[i];
                        for(int j=0;j<in_dim;j++)s+=in[j]*W1[j*HID_DIM+i];
                        h[i]=reluF(s);
                }
                for(int i=0;i<out_dim;i++){
                        float s=b2[i];
                        for(int j=0;j<HID_DIM;j++)s+=h[j]*W2[j*out_dim+i];
                        out[i]=(out_dim<=4)?sigF(s):s;
                }
        }

        // Get weight pointers for a specific mode+identity
        struct WeightSet{
                const float*tW1,*tb1,*tW2,*tb2;
                const float*iW1,*ib1,*iW2,*ib2;
                const float*pW1,*pb1,*pW2,*pb2;
                const float*vW1,*vb1,*vW2,*vb2;   // value_net
        };

        WeightSet getWeights(int gameMode,int identity){
                WeightSet w;
                if(gameMode==2){
                        if(identity==1){
                                w.tW1=ZHU_TGT_W1;w.tb1=ZHU_TGT_B1;w.tW2=ZHU_TGT_W2;w.tb2=ZHU_TGT_B2;
                                w.iW1=ZHU_ITEM_W1;w.ib1=ZHU_ITEM_B1;w.iW2=ZHU_ITEM_W2;w.ib2=ZHU_ITEM_B2;
                                w.pW1=ZHU_POST_W1;w.pb1=ZHU_POST_B1;w.pW2=ZHU_POST_W2;w.pb2=ZHU_POST_B2;
                                w.vW1=ZHU_VAL_W1;w.vb1=ZHU_VAL_B1;w.vW2=ZHU_VAL_W2;w.vb2=ZHU_VAL_B2;
                        }else if(identity==2){
                                w.tW1=ZHONG_TGT_W1;w.tb1=ZHONG_TGT_B1;w.tW2=ZHONG_TGT_W2;w.tb2=ZHONG_TGT_B2;
                                w.iW1=ZHONG_ITEM_W1;w.ib1=ZHONG_ITEM_B1;w.iW2=ZHONG_ITEM_W2;w.ib2=ZHONG_ITEM_B2;
                                w.pW1=ZHONG_POST_W1;w.pb1=ZHONG_POST_B1;w.pW2=ZHONG_POST_W2;w.pb2=ZHONG_POST_B2;
                                w.vW1=ZHONG_VAL_W1;w.vb1=ZHONG_VAL_B1;w.vW2=ZHONG_VAL_W2;w.vb2=ZHONG_VAL_B2;
                        }else if(identity==3){
                                w.tW1=NEI_TGT_W1;w.tb1=NEI_TGT_B1;w.tW2=NEI_TGT_W2;w.tb2=NEI_TGT_B2;
                                w.iW1=NEI_ITEM_W1;w.ib1=NEI_ITEM_B1;w.iW2=NEI_ITEM_W2;w.ib2=NEI_ITEM_B2;
                                w.pW1=NEI_POST_W1;w.pb1=NEI_POST_B1;w.pW2=NEI_POST_W2;w.pb2=NEI_POST_B2;
                                w.vW1=NEI_VAL_W1;w.vb1=NEI_VAL_B1;w.vW2=NEI_VAL_W2;w.vb2=NEI_VAL_B2;
                        }else{
                                w.tW1=FAN_TGT_W1;w.tb1=FAN_TGT_B1;w.tW2=FAN_TGT_W2;w.tb2=FAN_TGT_B2;
                                w.iW1=FAN_ITEM_W1;w.ib1=FAN_ITEM_B1;w.iW2=FAN_ITEM_W2;w.ib2=FAN_ITEM_B2;
                                w.pW1=FAN_POST_W1;w.pb1=FAN_POST_B1;w.pW2=FAN_POST_W2;w.pb2=FAN_POST_B2;
                                w.vW1=FAN_VAL_W1;w.vb1=FAN_VAL_B1;w.vW2=FAN_VAL_W2;w.vb2=FAN_VAL_B2;
                        }
                }else{
                        w.tW1=MELEE_TGT_W1;w.tb1=MELEE_TGT_B1;w.tW2=MELEE_TGT_W2;w.tb2=MELEE_TGT_B2;
                        w.iW1=MELEE_ITEM_W1;w.ib1=MELEE_ITEM_B1;w.iW2=MELEE_ITEM_W2;w.ib2=MELEE_ITEM_B2;
                        w.pW1=MELEE_POST_W1;w.pb1=MELEE_POST_B1;w.pW2=MELEE_POST_W2;w.pb2=MELEE_POST_B2;
                        w.vW1=MELEE_VAL_W1;w.vb1=MELEE_VAL_B1;w.vW2=MELEE_VAL_W2;w.vb2=MELEE_VAL_B2;
                }
                return w;
        }

        // Standardised 20-dim feature extractor - matches self_play.cpp exactly.
        // If ran<0 (target selection phase), ran/digits/nhurt slots are zeroed.
        void extractFeatures(int n,int myIdx,const vector<int>&HP,const vector<int>&EHP,
                             const vector<int>&fl,const vector<int>&ed,const vector<int>&re,
                             const vector<int>&ch,int turn,float*feat,int ran=-1,int nhurt=0){
                feat[0]=n/10.0f;
                feat[1]=myIdx/10.0f;
                feat[2]=HP[myIdx]/10.0f;
                feat[3]=EHP[myIdx]/20.0f;
                feat[4]=fl[myIdx]/5.0f;
                feat[5]=ed[myIdx]/5.0f;
                feat[6]=re[myIdx]/5.0f;
                feat[7]=ch[myIdx]/5.0f;
                vector<int>oth;
                for(int j=0;j<n;j++)if(j!=myIdx&&HP[j]+EHP[j]>0)oth.push_back(j);
                if(!oth.empty()){
                        int sHP=0,sEHP=0,sfl=0,sed=0,sre=0,sch=0,mn=INT_MAX,mx=0;
                        for(int j:oth){sHP+=HP[j];sEHP+=EHP[j];sfl+=fl[j];sed+=ed[j];sre+=re[j];sch+=ch[j];mn=min(mn,HP[j]);mx=max(mx,HP[j]);}
                        feat[8]=sHP/90.0f;feat[9]=sEHP/180.0f;feat[10]=sfl/50.0f;feat[11]=sed/50.0f;feat[12]=sre/50.0f;feat[13]=sch/50.0f;
                        feat[14]=mn/10.0f;feat[15]=mx/10.0f;
                }else{for(int k=8;k<=15;k++)feat[k]=0;}
                feat[16]=turn/50.0f;
                if(ran>=0){
                        feat[17]=ran/999999.0f;
                        feat[18]=((ran==0)?1:(int)log10(ran)+1)/6.0f;
                        feat[19]=nhurt/20.0f;
                }else{
                        feat[17]=0.0f;feat[18]=0.0f;feat[19]=0.0f;
                }
        }

        // ====== value_net: V(state | ran=x) ======
        // Returns sigmoid output in (0,1) - predicts expected final outcome (win prob).
        float evalValue(int n,int myIdx,const vector<int>&HP,const vector<int>&EHP,
                        const vector<int>&fl,const vector<int>&ed,const vector<int>&re,
                        const vector<int>&ch,int turn,int ran,int nhurt,
                        int gameMode=1,const vector<int>*identityPtr=nullptr){
                int myId=1;
                if(gameMode==2&&identityPtr)myId=(*identityPtr)[myIdx];
                WeightSet w=getWeights(gameMode,myId);
                float feat[IN_DIM];
                extractFeatures(n,myIdx,HP,EHP,fl,ed,re,ch,turn,feat,ran,nhurt);
                float v;
                forward(feat,w.vW1,w.vb1,w.vW2,w.vb2,&v,IN_DIM,N_VALUE);
                return v;
        }

        // ====== Pure MLP target selection ======
        int chooseTarget(int n,int myIdx,const vector<int>&HP,const vector<int>&EHP,
                         const vector<int>&fl,const vector<int>&ed,const vector<int>&re,
                         const vector<int>&ch,int turn,sfmt216091&rng,int difficulty,
                         int gameMode=1,const vector<int>*identityPtr=nullptr){
                int myId=1;
                if(gameMode==2&&identityPtr)myId=(*identityPtr)[myIdx];
                WeightSet w=getWeights(gameMode,myId);
                float feat[IN_DIM];
                extractFeatures(n,myIdx,HP,EHP,fl,ed,re,ch,turn,feat);  // ran=-1 -> zeroed slots
                float logits[N_TARGET];
                forward(feat,w.tW1,w.tb1,w.tW2,w.tb2,logits,IN_DIM,N_TARGET);
                vector<int>cand;
                for(int j=0;j<n;j++)if(j!=myIdx&&HP[j]+EHP[j]>0)cand.push_back(j);
                if(cand.empty())return -1;
                float eps=0.0f;
                if(difficulty==1)eps=0.5f;
                else if(difficulty==2)eps=0.15f;
                else eps=0.02f;
                uniform_real_distribution<float>ud(0.0f,1.0f);
                if(ud(rng)<eps)return cand[rng()%cand.size()];
                int best=cand[0];
                float bestLog=-1e30f;
                for(int j:cand)if(logits[j]>bestLog){bestLog=logits[j];best=j;}
                return best;
        }

        // ====== Pure MLP item decision ======
        void decideItems(int n,int myIdx,const vector<int>&HP,const vector<int>&EHP,
                         const vector<int>&fl,const vector<int>&ed,const vector<int>&re,
                         const vector<int>&ch,int turn,int ran,int nhurt,
                         sfmt216091&rng,int difficulty,
                         bool&useFlip,bool&useEdit,bool&useReroll,bool&useChange,
                         bool isAttacker,int targetIdx=-1,bool selfTargetFlag=false,
                         int gameMode=1,const vector<int>*identityPtr=nullptr){
                useFlip=false;useEdit=false;useReroll=false;useChange=false;
                int myId=1;
                if(gameMode==2&&identityPtr)myId=(*identityPtr)[myIdx];
                WeightSet w=getWeights(gameMode,myId);
                float feat[IN_DIM];
                extractFeatures(n,myIdx,HP,EHP,fl,ed,re,ch,turn,feat,ran,nhurt);
                float p[N_ITEM];
                forward(feat,w.iW1,w.ib1,w.iW2,w.ib2,p,IN_DIM,N_ITEM);
                float thresh=0.5f;
                if(difficulty==1)thresh=0.4f;
                else if(difficulty==2)thresh=0.45f;
                if(fl[myIdx]>0&&p[0]>thresh)useFlip=true;
                if(ed[myIdx]>0&&p[1]>thresh&&isAttacker)useEdit=true;
                if(re[myIdx]>0&&p[2]>thresh&&isAttacker)useReroll=true;
                if(ch[myIdx]>0&&p[3]>thresh)useChange=true;
        }

        // ====== Pure MLP post-item choice (1-4 digits: choose flip/edit/reroll/change) ======
        int choosePostItem(int n,int myIdx,const vector<int>&HP,const vector<int>&EHP,
                           const vector<int>&fl,const vector<int>&ed,const vector<int>&re,
                           const vector<int>&ch,int turn,int ran,int nhurt,
                           sfmt216091&rng,int difficulty,
                           int gameMode=1,const vector<int>*identityPtr=nullptr){
                int myId=1;
                if(gameMode==2&&identityPtr)myId=(*identityPtr)[myIdx];
                WeightSet w=getWeights(gameMode,myId);
                float feat[IN_DIM];
                extractFeatures(n,myIdx,HP,EHP,fl,ed,re,ch,turn,feat,ran,nhurt);
                float p[N_ITEM];
                forward(feat,w.pW1,w.pb1,w.pW2,w.pb2,p,IN_DIM,N_ITEM);
                float eps=0.0f;
                if(difficulty==1)eps=0.3f;
                else if(difficulty==2)eps=0.1f;
                else eps=0.02f;
                uniform_real_distribution<float>ud(0.0f,1.0f);
                if(ud(rng)<eps)return rng()%5;
                int best=0;
                for(int i=1;i<4;i++)if(p[i]>p[best])best=i;
                return best+1;
        }

        // ====== MLP-based value, used by getBestEdit (replaces value_of_math) ======
        // Forward declaration of helper (defined below) so getBestEdit can use it.
        inline int hurtOf(int x){
                int hits=0;
                char s[9]={};
                itoa(x,s,10);
                int l=strlen(s);
                for(int i=0;i<l;i++)for(int j=i+1;j<l;j++){
                        int v=(s[i]^48)*10+(s[j]^48);
                        if(v==69||v==78||v==91)hits++;
                }
                int dg=(x==0)?1:(int)log10(x)+1;
                if(dg==5)hits<<=1;
                return hits;
        }

        // Edit position search - now driven by value_net (no rule-based scoring).
        // For each candidate (pos, delta), evaluate V(state | ran=new_value) and pick the best.
        // The "do actually use edit" check (caller compares new value vs current) also uses value_net.
        void getBestEdit(int n,int myIdx,const vector<int>&HP,const vector<int>&EHP,
                         const vector<int>&fl,const vector<int>&ed,const vector<int>&re,
                         const vector<int>&ch,int turn,int ran,int nhurt,
                         int&pos,int&delta,int gameMode=1,const vector<int>*identityPtr=nullptr){
                int myId=1;
                if(gameMode==2&&identityPtr)myId=(*identityPtr)[myIdx];
                WeightSet w=getWeights(gameMode,myId);

                char str[9];
                itoa(ran,str,10);
                int len=strlen(str);

                auto evalValueOf=[&](int x)->float{
                        int h=hurtOf(x);
                        float feat[IN_DIM];
                        extractFeatures(n,myIdx,HP,EHP,fl,ed,re,ch,turn,feat,x,h);
                        float v;
                        forward(feat,w.vW1,w.vb1,w.vW2,w.vb2,&v,IN_DIM,N_VALUE);
                        return v;
                };

                float best=evalValueOf(ran);
                pos=0;delta=1;
                for(int p2=0;p2<len;p2++){
                        int d=str[p2]-'0';
                        for(int dl=-1;dl<=1;dl+=2){
                                int nd=((d+dl)%10+10)%10;
                                char ns[9];
                                strcpy(ns,str);
                                ns[p2]=nd+'0';
                                int nv=atoi(ns);
                                float v=evalValueOf(nv);
                                if(v>best){best=v;pos=p2;delta=dl;}
                        }
                }
        }

        // Convenience overload: given only `ran`, falls back to a context-free
        // evaluation (HP/others unknown) - used by callers that haven't been
        // migrated to pass full context. Produces same relative ordering as
        // the context-aware version for edit comparisons.
        void getBestEdit(int ran,int&pos,int&delta){
                // Minimal static context: 1v1 with full HP, no items, turn 0.
                // The relative comparison (old vs new number) is what matters.
                static const vector<int>HP={10,10},EHP={0,0},fl={0,0},ed={0,0},re={0,0},ch={0,0};
                getBestEdit(2,0,HP,EHP,fl,ed,re,ch,0,ran,hurtOf(ran),pos,delta,1,nullptr);
        }

        // ====== MLP-based change-target selection ======
        // For each alive opponent k, simulate "I attack k with current nhurt",
        // evaluate V(state') with value_net, pick k with the highest value.
        // Replaces the hardcoded "pick weakest HP" strategy.
        int chooseChangeTarget(int n,int myIdx,const vector<int>&HP,const vector<int>&EHP,
                               const vector<int>&fl,const vector<int>&ed,const vector<int>&re,
                               const vector<int>&ch,int turn,int ran,int nhurt,
                               sfmt216091&rng,int difficulty,
                               int gameMode=1,const vector<int>*identityPtr=nullptr){
                int myId=1;
                if(gameMode==2&&identityPtr)myId=(*identityPtr)[myIdx];
                WeightSet w=getWeights(gameMode,myId);

                vector<int>cand;
                for(int k=0;k<n;k++)if(k!=myIdx&&HP[k]+EHP[k]>0)cand.push_back(k);
                if(cand.empty())return -1;

                // Epsilon-greedy: with small prob, pick a random target (difficulty-scaled).
                float eps=0.0f;
                if(difficulty==1)eps=0.4f;
                else if(difficulty==2)eps=0.12f;
                else eps=0.02f;
                uniform_real_distribution<float>ud(0.0f,1.0f);
                if(ud(rng)<eps)return cand[rng()%cand.size()];

                int best=cand[0];
                float bestV=-1e30f;
                for(int k:cand){
                        // Simulate damage to k (do NOT mutate caller's vectors).
                        vector<int>HP2=HP,EHP2=EHP;
                        int dmg=nhurt;
                        if(EHP2[k]>=dmg){EHP2[k]-=dmg;}
                        else{dmg-=EHP2[k];EHP2[k]=0;HP2[k]=max(0,HP2[k]-dmg);}

                        float feat[IN_DIM];
                        extractFeatures(n,myIdx,HP2,EHP2,fl,ed,re,ch,turn,feat,ran,nhurt);
                        float v;
                        forward(feat,w.vW1,w.vb1,w.vW2,w.vb2,&v,IN_DIM,N_VALUE);
                        if(v>bestV){bestV=v;best=k;}
                }
                return best;
        }
}
