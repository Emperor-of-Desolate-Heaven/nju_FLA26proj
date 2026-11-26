#Q = {s0,s1,s2,s3,go,cp,te,c0,c1,tail,er,sk,cpy,bad,ber,w0,w1,w2,w3,w4,w5,w6,w7,w8,w9,w10,w11,w12,halt_ok,halt_bad}
#S = {0,1,#}
#G = {0,1,#,_,i,l,e,g,a,n,p,u,t}
#q0 = s0
#B = _
#F = {halt_ok,halt_bad}
#N = 3

; the transition functions
; 阶段0 格式校验

; s0 x还没读到数字
s0 0__ 0__ r** s1
s0 1__ 1__ r** s1
s0 #__ #__ r** bad
s0 ___ ___ *** bad
; s1 x至少一位
s1 0__ 0__ r** s1
s1 1__ 1__ r** s1
s1 #__ #__ r** s2
s1 ___ ___ *** bad
; s2 y还没读到，刚过#
s2 0__ 0__ r** s3
s2 1__ 1__ r** s3
s2 #__ #__ r** bad
s2 ___ ___ *** bad
; s3 y至少一位
s3 0__ 0__ r** s3
s3 1__ 1__ r** s3
s3 #__ #__ r** bad
s3 ___ ___ l** go

; 阶段1 在第二带复制x,把两个头置为最低位

; go 往回走到x最高位
go *__ *__ l** go
go ___ ___ r** cp
; cp 复制x
cp 0__ 00_ rr* cp
cp 1__ 11_ rr* cp
cp #__ #__ r** te
; te 将两个头置于x,y 最低位（最右端）
te 0__ 0__ r** te
te 1__ 1__ r** te
te ___ ___ ll* c0 

;阶段2 逐位加法，结果写在第三带

;c0 进位0
c0 00_ 000 llr c0
c0 01_ 011 llr c0
c0 10_ 101 llr c0
c0 11_ 110 llr c1
c0 0__ 0_0 l*r c0
c0 1__ 1_1 l*r c0
c0 #0_ #00 *lr c0      
c0 #1_ #11 *lr c0
c0 #__ #__ r** tail
;c1 进位1
c1 00_ 001 llr c0      
c1 01_ 010 llr c1      
c1 10_ 100 llr c1      
c1 11_ 111 llr c1      
c1 0__ 0_1 l*r c0      
c1 1__ 1_0 l*r c1      
c1 #0_ #01 *lr c0      
c1 #1_ #10 *lr c1      
c1 #__ #_1 **r c0 

; 阶段3 清空带1，反向复制带3到带1并清空前导0

; tail 带1从y开头走到末尾空白
tail 0__ 0__ r** tail
tail 1__ 1__ r** tail
tail ___ ___ l** er
;er 擦空1带，同时第三带读写头移动到最高位
er 0__ ___ l** er
er 1__ ___ l** er
er #__ ___ l** er
er ___ ___ r*l sk
; sk：跳过 tape3 上的前导 0
sk __0 ___ **l sk      ; 这一位是 0，丢掉，h3 左移
sk __1 1__ r*l cpy     ; 遇到第一个 1，写到 tape1 的 0 号格
sk ___ 0__ *** halt_ok ; 全是 0：补一个 0 后停机
; cpy：把剩下的位依次写到 tape1
cpy __0 0__ r*l cpy
cpy __1 1__ r*l cpy
cpy ___ ___ *** halt_ok

; 阶段4 处理非法输入
; bad：h1 走到行尾
bad *__ *__ r** bad
bad ___ ___ l** ber
;ber 擦除1带
ber 0__ ___ l** ber
ber 1__ ___ l** ber
ber #__ ___ l** ber
ber ___ ___ r** w0
; w0~w12 写illgeal_input
w0 ___ i__ r** w1
w1 ___ l__ r** w2
w2 ___ l__ r** w3
w3 ___ e__ r** w4
w4 ___ g__ r** w5
w5 ___ a__ r** w6
w6 ___ l__ r** w7
w7 ___ ___ r** w8
w8 ___ i__ r** w9
w9 ___ n__ r** w10
w10 ___ p__ r** w11
w11 ___ u__ r** w12
w12 ___ t__ r** halt_bad