#Q = {p0,cp,back,m0,m1,repos1,repos2,cmp0,to_end,er,decide,tw1,tw2,tw3,tw4,fw1,fw2,fw3,fw4,fw5,halt_true,halt_false}
#S = {0,1}
#G = {0,1,_,t,r,u,e,f,a,l,s}
#q0 = p0
#B = _
#F = {halt_true,halt_false}
#N = 2
; the transition functions

;第一步，复制tape1到tape2

; p0 开始检测有没有输入
p0 0_ 00 rr cp
p0 1_ 11 rr cp
p0 __ _t ** decide ;空串符合，写标记t
; cp 复制
cp 0_ 00 rr cp
cp 1_ 11 rr cp
cp __ __ ll back
; back 都回到开头
back ** ** ll back
back __ __ rr m0

;第二步，双指针异步找中点并比较

; m0 指针1动了偶数步
m0 0* 0* r* m1
m0 1* 1* r* m1
m0 _* _* ** repos1 ;走偶数步
; m1 指针1动了奇数步
m1 0* 0* rr m0            
m1 1* 1* rr m0
m1 _* _f ** to_end ;长度为奇数，因为指针1走了奇数步就遇到了空白，写标记f
;repose1, repose2 h1回到起点
repos1 _* _* l* repos2
repos2 ** ** l* repos2
repos2 _* _* r* cmp0
;cmp0 比较tape1[0..] 与 tape2[m..]
cmp0 00 00 rr cmp0
cmp0 11 11 rr cmp0
cmp0 01 0f ** to_end      ; 不等：tape2 写标记 f
cmp0 10 1f ** to_end
cmp0 *_ *t ** to_end

;第三步，擦空tape1并写结果
;to_end h1回到终点
to_end 0* 0* r* to_end
to_end 1* 1* r* to_end
to_end _* _* l* er
; er 擦除1带
er 0* _* l* er
er 1* _* l* er
er _* _* r* decide
;decide 根据标记决定写什么
decide _t __ ** tw1
decide _f __ ** fw1
;tw1~tw4 写true
tw1 __ t_ r* tw2
tw2 __ r_ r* tw3
tw3 __ u_ r* tw4
tw4 __ e_ ** halt_true
;fw1~fw5,写false
fw1 __ f_ r* fw2
fw2 __ a_ r* fw3
fw3 __ l_ r* fw4
fw4 __ s_ r* fw5
fw5 __ e_ ** halt_false