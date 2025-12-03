#coding=utf-8
import sys,os
import time
import random
import subprocess

def foo():
    stinfo = subprocess.STARTUPINFO(
        hStdInput=subprocess.STARTF_USESTDHANDLES,
        hStdOutput=subprocess.STARTF_USESTDHANDLES,
        hStdError=subprocess.STARTF_USESTDHANDLES,
    )
    pp = subprocess.Popen([
        os.path.join(os.path.dirname(__file__),'.\\build\\Release\\wmstatus.exe'),
        ],
        stdin=subprocess.PIPE,stdout=subprocess.PIPE, stderr=subprocess.PIPE,
        bufsize=1,text=True,encoding='gbk'
        )
    while 1:
        print([pp.stdout.readline()])
        time.sleep(2)
        pp.stdin.write(['c\n','m\n'][random.randint(0,1)])
    return 0

foo()