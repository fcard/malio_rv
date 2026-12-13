#ifndef MACROS_H
#define MACROS_H

#define R_AUX s11
#define R_AUX2 s10
#define SYSTEM_TIME_RETURN a0

.macro remai($rd,$addr,$value)
  lw R_AUX, $addr
  li R_AUX2, $value
  rem $rd, R_AUX, R_AUX2
.end_macro

.macro transfer.w($addr1, $addr2)
  lw R_AUX, $addr1
  la R_AUX2, $addr2
  sw R_AUX, 0(R_AUX2)
.end_macro

.macro set.w($value, $address)
  la R_AUX, $address
  sw $value, 0(R_AUX)
.end_macro

.macro set.i.w($value, $address)
  la R_AUX, $address
  li R_AUX2, $value
  sw R_AUX2, 0(R_AUX)
.end_macro

.macro set.i.b($rt, $add, $value)
  li R_AUX, $value
  sb R_AUX, $add($rt)
.end_macro

.macro set2.i.b($rt1, $add1, $rt2, $add2, $value)
  li R_AUX, $value
  sb R_AUX, $add1($rt1)
  sb R_AUX, $add2($rt2)
.end_macro

.macro load.w($rd,$address)
  lw $rd, $address
.end_macro

.macro andi.w($rd, $rs, $value)
  li R_AUX, $value
  and $rd, $rs, R_AUX
.end_macro

.macro ori.w($rd, $rs, $value)
  li R_AUX, $value
  or $rd, $rs, R_AUX
.end_macro

.macro beqi($rs, $value, $label)
  li R_AUX, $value
  beq $rs, R_AUX, $label
.end_macro

.macro bnei($rs, $value, $label)
  li R_AUX, $value
  bne $rs, R_AUX, $label
.end_macro

.macro bgei($rs, $value, $label)
  li R_AUX, $value
  bge $rs, R_AUX, $label
.end_macro

.macro blti($rs, $value, $label)
  li R_AUX, $value
  blt $rs, R_AUX, $label
.end_macro

.macro beqa($addr1, $addr2, $label)
  lw R_AUX, $addr1
  lw R_AUX2, $addr2
  beq R_AUX, R_AUX2, $label
.end_macro

.macro beqar($address, $rs, $label)
  lw R_AUX, $address
  beq $rs, R_AUX, $label
.end_macro

.macro bnear($address, $rs, $label)
  lw R_AUX, $address
  bne R_AUX, $rs, $label
.end_macro

.macro inc($r)
  addi $r, $r, 1
.end_macro

.macro inc.a($address)
  la R_AUX2, $address
  lw R_AUX, 0(R_AUX2)
  addi R_AUX, R_AUX, 1
  sw R_AUX, 0(R_AUX2)
.end_macro

.macro dec($r)
  addi $r, $r, -1
.end_macro

.macro add.a($rd, $addr1, $addr2)
  lw $rd, $addr1
  lw R_AUX, $addr2
  add $rd, $rd, R_AUX
.end_macro

.macro bneai($address, $value, $label)
  lw R_AUX, $address
  li R_AUX2, $value
  bne R_AUX, R_AUX2, $label
.end_macro

.macro bgeai($address, $value, $label)
  lw R_AUX, $address
  li R_AUX2, $value
  bge R_AUX, R_AUX2, $label
.end_macro

.macro isub($rd, $value, $rs)
  li $rd, $value
  sub $rd, $rd, $rs
.end_macro

.macro isub2($rd, $value, $rs, $rt)
  li $rd, $value
  sub $rd, $rd, $rs
  sub $rd, $rd, $rt
.end_macro

.macro push_sp.1($v1)
  addi sp, sp, -4
  sw $v1, 0(sp)
.end_macro

.macro push_sp.2($v1, $v2)
  addi sp, sp, -8
  sw $v1, 0(sp)
  sw $v2, 4(sp)
.end_macro

.macro push_sp.3($v1, $v2, $v3)
  addi sp, sp, -12
  sw $v1, 0(sp)
  sw $v2, 4(sp)
  sw $v3, 8(sp)
.end_macro

.macro push_sp.4($v1, $v2, $v3, $v4)
  addi sp, sp, -16
  sw $v1, 0(sp)
  sw $v2, 4(sp)
  sw $v3, 8(sp)
  sw $v4, 12(sp)
.end_macro

.macro push_sp.5($v1, $v2, $v3, $v4, $v5)
  addi sp, sp, -20
  sw $v1, 0(sp)
  sw $v2, 4(sp)
  sw $v3, 8(sp)
  sw $v4, 12(sp)
  sw $v5, 16(sp)
.end_macro

.macro push_sp.6($v1, $v2, $v3, $v4, $v5, $v6)
  addi sp, sp, -24
  sw $v1, 0(sp)
  sw $v2, 4(sp)
  sw $v3, 8(sp)
  sw $v4, 12(sp)
  sw $v5, 16(sp)
  sw $v6, 20(sp)
.end_macro

.macro pull_sp.1($v1)
  lw $v1, 0(sp)
  addi sp, sp, 4
.end_macro

.macro pull_sp.2($v1, $v2)
  lw $v1, 0(sp)
  lw $v2, 4(sp)
  addi sp, sp, 8
.end_macro

.macro pull_sp.3($v1, $v2, $v3)
  lw $v1, 0(sp)
  lw $v2, 4(sp)
  lw $v3, 8(sp)
  addi sp, sp, 12
.end_macro

.macro pull_sp.4($v1, $v2, $v3, $v4)
  lw $v1, 0(sp)
  lw $v2, 4(sp)
  lw $v3, 8(sp)
  lw $v4, 12(sp)
  addi sp, sp, 16
.end_macro

.macro pull_sp.5($v1, $v2, $v3, $v4, $v5)
  lw $v1, 0(sp)
  lw $v2, 4(sp)
  lw $v3, 8(sp)
  lw $v4, 12(sp)
  lw $v5, 16(sp)
  addi sp, sp, 20
.end_macro

.macro pull_sp.6($v1, $v2, $v3, $v4, $v5, $v6)
  lw $v1, 0(sp)
  lw $v2, 4(sp)
  lw $v3, 8(sp)
  lw $v4, 12(sp)
  lw $v5, 16(sp)
  lw $v6, 20(sp)
  addi sp, sp, 24
.end_macro

.macro graphics.load_image.i($address, $layer, $x, $y)
  la a0, $address
  li a1, $layer
  li a2, $x
  li a3, $y
  call graphics.load_image 
.end_macro

.macro graphics.load_image.ir($address, $layer, $x, $y)
  la a0, $address
  li a1, $layer
  mv a2, $x
  mv a3, $y
  call graphics.load_image 
.end_macro

.macro graphics.clear_image.ir($address, $layer, $x, $y)
  la a0, $address
  li a1, $layer
  mv a2, $x
  mv a3, $y
  call graphics.clear_image 
.end_macro

.macro collision_boxes.get_address($rd, $x, $y)
  addi $rd, $x, 8
  srai $rd, $rd, 4
  srai R_AUX, $y, 4
  slli R_AUX, R_AUX, 4
  add $rd, $rd, R_AUX
  la R_AUX, collision_boxes
  add $rd, $rd, R_AUX
.end_macro 

.macro collision_boxes.get_address.sp($rd, $x, $y, $spx, $spy)
  addi $rd, $x, 8
  add $rd, $rd, $spx
  srai $rd, $rd, 4
  add R_AUX, $y, $spy
  srai R_AUX, R_AUX, 4
  slli R_AUX, R_AUX, 4
  add $rd, $rd, R_AUX
  la R_AUX, collision_boxes
  add $rd, $rd, R_AUX
.end_macro

.macro collision_boxes.get($rd, $x, $y)
  collision_boxes.get_address($rd, $x, $y)
  lb $rd, 0($rd)
.end_macro 

.macro collision_boxes.get.sp($rd, $x, $y, $spx, $spy)
  collision_boxes.get_address.sp($rd, $x, $y, $spx, $spy)
  lb $rd, 0($rd)
.end_macro 

.macro collision_boxes.get_address.aligned.waddr($rd, $collision_boxes, $x, $y)
  srai $rd, $x, 4
  add $rd, $rd, $y
  add $rd, $rd, $collision_boxes
.end_macro

.macro bricks.get_address.aligned($rd, $x, $y)
  srai $rd, $x, 3
  slli R_AUX, $y, 1
  add $rd, $rd, R_AUX
  la R_AUX, bricks
  add $rd, $rd, R_AUX
.end_macro

.macro bricks.get_address.aligned.waddr($rd, $bricks, $x, $y)
  srai $rd, $x, 3
  slli R_AUX, $y, 1
  add $rd, $rd, R_AUX
  add $rd, $rd, $bricks
.end_macro

.macro system.time()
  li a7, 30
  ecall
.end_macro

.macro system.sleep.r($rs)
  li a7, 32
  mv a0, $rs
  ecall
.end_macro

#endif
