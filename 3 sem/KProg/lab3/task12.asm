 org $8000
 ldaa #%10101010
 ldab #%01010101
 staa $8200
 stab $8220
 ldx #$8200
 ldy #$8220
loop:
 ldaa 0,x
 ldab 0,y
 staa $8101
 staa $8102
 stab $8103
 stab $8104
 ldaa #$4
p1:
 lsl $8101
 lsr $8102
 lsl $8103
 lsr $8104
 deca
 bne p1
 ldaa #$4
p2:
 lsr $8101
 lsl $8102
 lsr $8103
 lsl $8104
 deca
 bne p2
 ldaa $8101
 ldab $8103
 oraa $8104
 orab $8102
 staa 0,x
 stab 0,y
 cpx #$821f
 bhs end
 inx
 iny
 jmp loop
end:
 jmp end 