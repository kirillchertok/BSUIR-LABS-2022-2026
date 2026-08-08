 org $8000
 
 ldaa #%10011001
 ldab #%01100110
 
 xgdx
 clra
 clrb
 xgdx
 stab $6000
 staa $6001
 ldy #$8
 
loop:
 ldaa $6000
 anda #%10000000 
 clrb
 rola
 adcb #0
 xgdx
 lsla
 rolb
 adca #0
 xgdx
 abx
 lsl $6000
 
 ldaa $6001
 anda #%10000000 
 clrb
 rola
 adcb #0
 xgdx
 lsla
 rolb
 adca #0
 xgdx
 abx
 lsl $6001
 
 dey
 
 bne loop