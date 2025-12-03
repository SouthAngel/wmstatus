#include <stdio.h>
#include <windows.h>
#include <io.h>

#define TIMECR_SIZE 256


INT64 filetime2int64(const FILETIME *ftime){
    LARGE_INTEGER li;
    li.LowPart = ftime->dwLowDateTime;
    li.HighPart = ftime->dwHighDateTime;
    return li.QuadPart;
}

struct TimeST
{
    FILETIME i;
    FILETIME k;
    FILETIME u;
};

struct TimeCr
{
    unsigned char hp;
    struct TimeST timed[TIMECR_SIZE]; 
};


void pushTimeCr(struct TimeCr * const timec,struct TimeST *timeb){
    timec->hp += 1;
    memcpy(timec->timed+timec->hp,timeb,sizeof(struct TimeST));
}

void computePositionTimeDiff(const struct TimeCr * timec, UINT8 pos, INT64 *idleTime, INT64 *kernelTime, INT64 *userTime){
    UINT8 ppos = pos-1;
    *idleTime = filetime2int64(&(timec->timed[pos].i)) - filetime2int64(&(timec->timed[ppos].i));
    *kernelTime = filetime2int64(&(timec->timed[pos].k)) - filetime2int64(&(timec->timed[ppos].k));
    *userTime = filetime2int64(&(timec->timed[pos].u)) - filetime2int64(&(timec->timed[ppos].u));
}

void printCpuInfo() {
    static struct TimeCr timec;
    static struct TimeST timeb;
    static INT64 diffIdleTime,diffKernelTime,diffUserTime;
    GetSystemTimes(&timeb.i,&timeb.k,&timeb.u);
    pushTimeCr(&timec,&timeb);
    computePositionTimeDiff(&timec,timec.hp,&diffIdleTime,&diffKernelTime,&diffUserTime);
    float up = 1.0*(diffKernelTime+diffUserTime-diffIdleTime)/(diffKernelTime+diffUserTime);
    printf("%lld,%lld,%lld,%f\n",diffIdleTime,diffKernelTime,diffUserTime,up);
}

void printMemInfo() {
    static MEMORYSTATUSEX memstatus;
    memstatus.dwLength = sizeof(memstatus);
    GlobalMemoryStatusEx(&memstatus);
    printf("%d,%lld,%lld,%lld,%lld,%lld,%lld,%lld,%f\n",
        memstatus.dwMemoryLoad,
        memstatus.ullTotalPhys,
        memstatus.ullAvailPhys,
        memstatus.ullTotalPageFile,
        memstatus.ullAvailPageFile,
        memstatus.ullTotalVirtual,
        memstatus.ullAvailVirtual,
        memstatus.ullAvailExtendedVirtual,
        1.0*(memstatus.ullTotalPhys-memstatus.ullAvailPhys)/(memstatus.ullTotalPhys)
    );
}


int main(int argc, char** args) {
    static char inputBuf[8];
    static char quitFlag;
    printCpuInfo();
    fflush(stdout);
    while (1){
        scanf("%s",inputBuf);
        switch(inputBuf[0])
        {
        case 'q':
            quitFlag = 1;
            break;
        case 'c':
            printCpuInfo();
            break;
        case 'm':
            printMemInfo();
            break;
        
        default:
            break;
        }
        fflush(stdout);
        if (quitFlag==1){break;}
    }
}