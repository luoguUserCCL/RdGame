#include<bits/stdc++.h>
#include<fcntl.h>
#include<unistd.h>
#include<sys/types.h>
#ifndef O_BINARY
  #define O_BINARY 0
#endif
#ifdef _WIN32
  #include<windows.h>
#else
  #include<sys/wait.h>
  // POSIX compatibility shims so the same source compiles with GNU GCC.
  using HANDLE=int;
  using DWORD=unsigned;
  using BOOL=int;
  using LPVOID=void*;
  using LPCSTR=const char*;
  constexpr int INFINITE=-1;
  constexpr int STILL_ACTIVE=259;
  constexpr DWORD WAIT_OBJECT_0=0;
  constexpr DWORD WAIT_FAILED=0xFFFFFFFF;
  static inline DWORD WaitForSingleObject(HANDLE h,DWORD){int status;if(waitpid(h,&status,0)<0)return WAIT_FAILED;return WAIT_OBJECT_0;}
  static inline BOOL CloseHandle(HANDLE h){if(h>=0)close(h);return 1;}
#endif
#pragma GCC target("avx2")
#pragma GCC optimize("unroll-loops,tree-vectorize,Ofast")
using namespace std;

constexpr int DIM=10216;
constexpr int POP=128;
constexpr float LR=0.02f;
constexpr float SIGMA_INIT=0.1f;
const char*MODE_NAMES[]={"melee","zhu","zhong","nei","fan"};
const char*BIN_FILES[]={"weights_melee.bin","weights_zhu.bin","weights_zhong.bin","weights_nei.bin","weights_fan.bin"};

void save_binary(const string&path,const float*w,int dim){
        int fd=open(path.c_str(),O_WRONLY|O_CREAT|O_TRUNC|O_BINARY,0644);
        if(fd>=0){write(fd,w,sizeof(float)*dim);close(fd);}
}
bool load_binary(const string&path,float*w,int dim){
        int fd=open(path.c_str(),O_RDONLY|O_BINARY);if(fd<0)return false;
        size_t total=0;ssize_t n;
        while(total<(size_t)dim*sizeof(float)&&(n=read(fd,(char*)w+total,sizeof(float)*dim-total))>0)total+=n;
        close(fd);return total==(size_t)dim*sizeof(float);
}

struct Worker{
#ifdef _WIN32
        HANDLE hProcess=(HANDLE)-1,hInWrite=(HANDLE)-1,hOutRead=(HANDLE)-1;
#else
        pid_t pid=-1;int inWrite=-1,outRead=-1;
#endif

        bool start(){
#ifdef _WIN32
                HANDLE hInRead,hInWrite,hOutRead,hOutWrite;
                SECURITY_ATTRIBUTES sa={sizeof(SECURITY_ATTRIBUTES),NULL,TRUE};
                CreatePipe(&hInRead,&hInWrite,&sa,0);
                CreatePipe(&hOutRead,&hOutWrite,&sa,0);
                STARTUPINFOA si={sizeof(si)};
                si.dwFlags=STARTF_USESTDHANDLES;
                si.hStdInput=hInRead;si.hStdOutput=hOutWrite;si.hStdError=GetStdHandle(STD_ERROR_HANDLE);
                PROCESS_INFORMATION pi={};
                char cmd[]=".\\self_play.exe --worker";
                if(!CreateProcessA(NULL,cmd,NULL,NULL,TRUE,0,NULL,NULL,&si,&pi)){
                        printf("[ERROR] Failed to start self_play.exe. Error code: %lu\n",GetLastError());return false;
                }
                CloseHandle(hInRead);CloseHandle(hOutWrite);CloseHandle(pi.hThread);
                this->hProcess=pi.hProcess;this->hInWrite=hInWrite;this->hOutRead=hOutRead;
                return true;
#else
                int inPipe[2],outPipe[2];
                if(pipe(inPipe)<0){perror("pipe");return false;}
                if(pipe(outPipe)<0){perror("pipe");return false;}
                pid_t pid=fork();
                if(pid<0){perror("fork");return false;}
                if(pid==0){
                        // child: self_play --worker, stdin=inPipe[0], stdout=outPipe[1]
                        dup2(inPipe[0],0);dup2(outPipe[1],1);
                        close(inPipe[0]);close(inPipe[1]);close(outPipe[0]);close(outPipe[1]);
                        execlp("./self_play","./self_play","--worker",(char*)nullptr);
                        // fallback: try self_play.exe (wine-friendly naming)
                        execlp("./self_play.exe","./self_play.exe","--worker",(char*)nullptr);
                        perror("execlp");
                        _exit(127);
                }
                // parent
                close(inPipe[0]);close(outPipe[1]);
                this->pid=pid;this->inWrite=inPipe[1];this->outRead=outPipe[0];
                return true;
#endif
        }

        bool evaluate_melee(const float*w,float&score){
#ifdef _WIN32
                DWORD written,read_bytes;
                int cmd=1;
                if(!WriteFile(hInWrite,&cmd,sizeof(int),&written,NULL)||written!=sizeof(int))return false;
                if(!WriteFile(hInWrite,w,DIM*sizeof(float),&written,NULL)||written!=DIM*sizeof(float))return false;
                if(!ReadFile(hOutRead,&score,sizeof(float),&read_bytes,NULL)||read_bytes!=sizeof(float)){
                        printf("[ERROR] ReadFile failed in melee eval!\n");return false;}
                return true;
#else
                int cmd=1;
                if(write(inWrite,&cmd,sizeof(int))!=(ssize_t)sizeof(int))return false;
                ssize_t need=DIM*sizeof(float),sent=0;
                while(sent<need){ssize_t n=write(inWrite,(const char*)w+sent,need-sent);if(n<=0){perror("write");return false;}sent+=n;}
                ssize_t want=sizeof(float),got=0;
                while(got<want){ssize_t n=read(outRead,(char*)&score+got,want-got);if(n<=0){printf("[ERROR] read failed in melee eval!\n");return false;}got+=n;}
                return true;
#endif
        }

        bool evaluate(const float*w[4],float scores[4]){
#ifdef _WIN32
                DWORD written,read_bytes;
                int cmd=2;
                if(!WriteFile(hInWrite,&cmd,sizeof(int),&written,NULL)||written!=sizeof(int))return false;
                vector<float>packed(DIM*4);
                for(int i=0;i<4;i++)memcpy(&packed[i*DIM],w[i],DIM*sizeof(float));
                if(!WriteFile(hInWrite,packed.data(),DIM*4*sizeof(float),&written,NULL)||written!=DIM*4*sizeof(float))return false;
                if(!ReadFile(hOutRead,scores,4*sizeof(float),&read_bytes,NULL)||read_bytes!=4*sizeof(float)){
                        printf("[ERROR] ReadFile failed! self_play likely crashed.\n");return false;
                }
                return true;
#else
                int cmd=2;
                if(write(inWrite,&cmd,sizeof(int))!=(ssize_t)sizeof(int))return false;
                vector<float>packed(DIM*4);
                for(int i=0;i<4;i++)memcpy(&packed[i*DIM],w[i],DIM*sizeof(float));
                ssize_t need=(ssize_t)packed.size()*sizeof(float),sent=0;
                while(sent<need){ssize_t n=write(inWrite,(char*)packed.data()+sent,need-sent);if(n<=0){perror("write");return false;}sent+=n;}
                ssize_t want=4*sizeof(float),got=0;
                while(got<want){ssize_t n=read(outRead,(char*)scores+got,want-got);if(n<=0){printf("[ERROR] read failed! self_play likely crashed.\n");return false;}got+=n;}
                return true;
#endif
        }

        void stop(){
                int exit_sig=-1;
#ifdef _WIN32
                DWORD written;WriteFile(hInWrite,&exit_sig,sizeof(int),&written,NULL);
                WaitForSingleObject(hProcess,INFINITE);
                CloseHandle(hInWrite);CloseHandle(hOutRead);CloseHandle(hProcess);
#else
                write(inWrite,&exit_sig,sizeof(int));
                int status;waitpid(pid,&status,0);
                close(inWrite);close(outRead);
#endif
        }
};

struct SimpleES{
        vector<float>mean;float sigma;mt19937 rng;
        SimpleES(unsigned seed):rng(seed),sigma(SIGMA_INIT){mean.assign(DIM,0.0f);}
        void init_from_file(const string&path){
                load_binary(path,mean.data(),DIM);
                // 从 sigma 文件恢复,不存在则保持 SIGMA_INIT
                string sp=path+".sigma";
                int fd=open(sp.c_str(),O_RDONLY|O_BINARY);
                if(fd>=0){float s;ssize_t n=read(fd,&s,sizeof(float));close(fd);
                        if(n==sizeof(float)&&s>0&&s<=SIGMA_INIT)sigma=s;}
        }
        void save_sigma(const string&path)const{
                string sp=path+".sigma";
                int fd=open(sp.c_str(),O_WRONLY|O_CREAT|O_TRUNC|O_BINARY,0644);
                if(fd>=0){write(fd,&sigma,sizeof(float));close(fd);}
        }
};

signed main(int argc,char**argv){
        int max_gen=1000;
        int log_interval=10;
        for(int i=1;i<argc;i++){
                string arg=argv[i];
                auto parse=[&](const string&key){
                        if(arg.find(key+"=")==0)return arg.substr(key.size()+1);
                        if(arg==key&&i+1<argc)return string(argv[++i]);
                        return string("");
                };
                string v;
                if((v=parse("--gen")).size())max_gen=stoi(v);
                if((v=parse("--log")).size())log_interval=stoi(v);
        }
        if(log_interval<=0)log_interval=1;

        printf("\n=== Joint Training (Melee + Identity) ===\n");
        printf("Config: max_gen=%d, log_interval=%d, pop=%d, lr=%.3f, DIM=%d\n",max_gen,log_interval,POP,LR,DIM);
        Worker melee_worker;if(!melee_worker.start())return 1;
        Worker id_worker;if(!id_worker.start())return 1;

        SimpleES es_melee(42);
        es_melee.init_from_file(BIN_FILES[0]);
        SimpleES es_list[4]={SimpleES(100),SimpleES(200),SimpleES(300),SimpleES(400)};
        for(int i=0;i<4;i++)es_list[i].init_from_file(BIN_FILES[i+1]);

        for(int gen=0;gen<max_gen;gen++){
                // ---- Melee noise + offspring ----
                vector<vector<float>>m_noise(POP,vector<float>(DIM));
                vector<vector<float>>m_pop(POP,vector<float>(DIM));
                vector<float>m_fitness(POP);
                for(int i=0;i<POP;i++){
                        for(int d=0;d<DIM;d++){
                                normal_distribution<float>nd(0,1);
                                m_noise[i][d]=nd(es_melee.rng);
                                m_pop[i][d]=es_melee.mean[d]+es_melee.sigma*m_noise[i][d];
                        }
                }

                // ---- Identity noise + offspring ----
                vector<vector<vector<float>>>noise(4,vector<vector<float>>(POP,vector<float>(DIM)));
                vector<vector<vector<float>>>pop(4,vector<vector<float>>(POP,vector<float>(DIM)));
                vector<array<float,4>>fitness(POP);

                for(int id=0;id<4;id++){
                        for(int i=0;i<POP;i++){
                                for(int d=0;d<DIM;d++){
                                        normal_distribution<float>nd(0,1);
                                        noise[id][i][d]=nd(es_list[id].rng);
                                        pop[id][i][d]=es_list[id].mean[d]+es_list[id].sigma*noise[id][i][d];
                                }
                        }
                }

                // ---- Evaluate melee ----
                for(int i=0;i<POP;i++){
                        float s=0;if(!melee_worker.evaluate_melee(m_pop[i].data(),s)){printf("[ERROR] Melee eval failed at pop %d\n",i);return 1;}
                        m_fitness[i]=s;
                }

                // ---- Evaluate identity ----
                for(int i=0;i<POP;i++){
                        const float*w[4]={pop[0][i].data(),pop[1][i].data(),pop[2][i].data(),pop[3][i].data()};
                        float scores[4]={0};
                        if(!id_worker.evaluate(w,scores)){printf("[ERROR] Eval failed at pop %d\n",i);return 1;}
                        for(int id=0;id<4;id++)fitness[i][id]=scores[id];
                }

                // ---- Update melee ----
                {
                        vector<int>idx(POP);iota(idx.begin(),idx.end(),0);
                        sort(idx.begin(),idx.end(),[&](int a,int b){return m_fitness[a]>m_fitness[b];});
                        vector<float>u(POP,0.0f);
                        for(int i=0;i<POP/2;i++)u[idx[i]]=max(0.0f,(float)log(POP/2.0f+1.0f)-log((float)i+1.0f));
                        float sum_u=0;for(int i=0;i<POP;i++)sum_u+=u[i];
                        if(sum_u>0)for(int i=0;i<POP;i++)u[i]/=sum_u;
                        for(int d=0;d<DIM;d++){float grad=0;for(int i=0;i<POP;i++)grad+=u[i]*m_noise[i][d];es_melee.mean[d]+=LR*grad/es_melee.sigma;}
                        es_melee.sigma*=0.999f;
                }

                // ---- Update identity ----
                for(int id=0;id<4;id++){
                        vector<int>idx(POP);iota(idx.begin(),idx.end(),0);
                        sort(idx.begin(),idx.end(),[&](int a,int b){return fitness[a][id]>fitness[b][id];});
                        vector<float>u(POP,0.0f);
                        for(int i=0;i<POP/2;i++){
                                u[idx[i]]=max(0.0f,(float)log(POP/2.0f+1.0f)-log((float)i+1.0f));
                        }
                        float sum_u=0;for(int i=0;i<POP;i++)sum_u+=u[i];
                        if(sum_u>0)for(int i=0;i<POP;i++)u[i]/=sum_u;
                        for(int d=0;d<DIM;d++){
                                float grad=0;
                                for(int i=0;i<POP;i++)grad+=u[i]*noise[id][i][d];
                                es_list[id].mean[d]+=LR*grad/es_list[id].sigma;
                        }
                        es_list[id].sigma*=0.999f;
                }

                if(gen%log_interval==0||gen==max_gen-1){
                        float melee_score=0;melee_worker.evaluate_melee(es_melee.mean.data(),melee_score);
                        save_binary(BIN_FILES[0],es_melee.mean.data(),DIM);
                        es_melee.save_sigma(BIN_FILES[0]);
                        printf("Gen %4d | melee: %.2f (σ=%.5f)\n",gen,melee_score,es_melee.sigma);
                        const float*w[4]={es_list[0].mean.data(),es_list[1].mean.data(),es_list[2].mean.data(),es_list[3].mean.data()};
                        float best[4]={0};id_worker.evaluate(w,best);
                        for(int id=0;id<4;id++){
                                save_binary(BIN_FILES[id+1],es_list[id].mean.data(),DIM);
                                es_list[id].save_sigma(BIN_FILES[id+1]);
                                printf("Gen %4d | %s: %.2f (σ=%.5f)\n",gen,MODE_NAMES[id+1],best[id],es_list[id].sigma);
                        }
                }
        }
        save_binary(BIN_FILES[0],es_melee.mean.data(),DIM);es_melee.save_sigma(BIN_FILES[0]);
        for(int id=0;id<4;id++){save_binary(BIN_FILES[id+1],es_list[id].mean.data(),DIM);es_list[id].save_sigma(BIN_FILES[id+1]);}
        melee_worker.stop();id_worker.stop();
        printf("\nTraining complete (melee + identity)!\n");
        return 0;
}
