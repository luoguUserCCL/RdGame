#include<bits/stdc++.h>
#include<unistd.h>
#include<fcntl.h>
#include<sys/stat.h>
#ifdef _WIN32
  #include<io.h>
  #ifndef O_BINARY
    #define O_BINARY 0
  #endif
#else
  #ifndef O_BINARY
    #define O_BINARY 0
  #endif
#endif
#pragma GCC target("avx2")
#pragma GCC optimize("unroll-loops,tree-vectorize,Ofast")
using namespace std;

constexpr int IN_DIM=20;
constexpr int HID_DIM=99;
constexpr int NUM_TARGETS=10;
constexpr int NUM_ITEM_OUT=4;
constexpr int NUM_VALUE_OUT=1;
constexpr int DIM=10216;
const char*MODE_NAMES[]={"melee","zhu","zhong","nei","fan"};

void write_all(int fd,const char*s){write(fd,s,strlen(s));}
void write_arr(int fd,const char*name,const vector<float>&v){
        char hdr[128];int hlen=snprintf(hdr,sizeof(hdr),"static const float %s[%d]={",name,(int)v.size());write(fd,hdr,hlen);
        for(size_t i=0;i<v.size();i++){if(i)write(fd,",",1);char num[32];int nlen=snprintf(num,sizeof(num),"%.6ff",v[i]);write(fd,num,nlen);}
        write(fd,"};\n",3);
}

signed main(){
        for(int m=0;m<5;m++){
                string bin_path=string("weights_")+MODE_NAMES[m]+".bin";
                string h_path=string("weights_")+MODE_NAMES[m]+".h";
                int fd=open(bin_path.c_str(),O_RDONLY|O_BINARY);
                if(fd<0){printf("Skipping %s (not found)\n",bin_path.c_str());continue;}
                struct stat st;fstat(fd,&st);
                if(st.st_size!=DIM*sizeof(float)){printf("Skipping %s (invalid size)\n",bin_path.c_str());close(fd);continue;}
                vector<float>data(DIM);read(fd,data.data(),DIM*sizeof(float));close(fd);
                float*p=data.data();
                auto read_vec=[&](int size){vector<float>v(p,p+size);p+=size;return v;};
                vector<vector<float>>vecs(16);
                vecs[0]=read_vec(IN_DIM*HID_DIM);vecs[1]=read_vec(HID_DIM);vecs[2]=read_vec(HID_DIM*NUM_TARGETS);vecs[3]=read_vec(NUM_TARGETS);
                vecs[4]=read_vec(IN_DIM*HID_DIM);vecs[5]=read_vec(HID_DIM);vecs[6]=read_vec(HID_DIM*NUM_ITEM_OUT);vecs[7]=read_vec(NUM_ITEM_OUT);
                vecs[8]=read_vec(IN_DIM*HID_DIM);vecs[9]=read_vec(HID_DIM);vecs[10]=read_vec(HID_DIM*NUM_ITEM_OUT);vecs[11]=read_vec(NUM_ITEM_OUT);
                vecs[12]=read_vec(IN_DIM*HID_DIM);vecs[13]=read_vec(HID_DIM);vecs[14]=read_vec(HID_DIM*NUM_VALUE_OUT);vecs[15]=read_vec(NUM_VALUE_OUT);
                int out_fd=open(h_path.c_str(),O_WRONLY|O_CREAT|O_TRUNC|O_BINARY,0644);
                if(out_fd<0){printf("Failed to write %s\n",h_path.c_str());continue;}
                write_all(out_fd,"// Auto-generated from .bin (includes value_net)\n");
                write_arr(out_fd,"AI_TGT_W1",vecs[0]);write_arr(out_fd,"AI_TGT_B1",vecs[1]);
                write_arr(out_fd,"AI_TGT_W2",vecs[2]);write_arr(out_fd,"AI_TGT_B2",vecs[3]);write_all(out_fd,"\n");
                write_arr(out_fd,"AI_ITEM_W1",vecs[4]);write_arr(out_fd,"AI_ITEM_B1",vecs[5]);
                write_arr(out_fd,"AI_ITEM_W2",vecs[6]);write_arr(out_fd,"AI_ITEM_B2",vecs[7]);write_all(out_fd,"\n");
                write_arr(out_fd,"AI_POST_W1",vecs[8]);write_arr(out_fd,"AI_POST_B1",vecs[9]);
                write_arr(out_fd,"AI_POST_W2",vecs[10]);write_arr(out_fd,"AI_POST_B2",vecs[11]);write_all(out_fd,"\n");
                write_arr(out_fd,"AI_VAL_W1",vecs[12]);write_arr(out_fd,"AI_VAL_B1",vecs[13]);
                write_arr(out_fd,"AI_VAL_W2",vecs[14]);write_arr(out_fd,"AI_VAL_B2",vecs[15]);
                close(out_fd);
                printf("Converted %s -> %s\n",bin_path.c_str(),h_path.c_str());
        }
        return 0;
}