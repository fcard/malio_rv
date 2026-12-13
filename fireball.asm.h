.data
fireball.position_map: .space 2048
fireball.count: .word 0

.text
fireball.interaction:
  la t0, fireball.interaction.move
  sw t0, 0(a7)

  la t2, fireball.position_map
  srai t0, a0, 3
  slli t0, t0, 1
  srai t1, a1, 3
  slli t1, t1, 6
  add t0, t0, t1
  add t0, t0, t2

  lb t1, 0(t0)
  addi t1, t1, 1
  sb t1, 0(t0)
  lb t1, 1(t0)
  add t1, t1, s3
  sb t1, 1(t0)
  
fireball.interaction.move:
  addi sp, sp, -24
  sw ra, 0(sp)
  sw s0, 4(sp)
  sw s1, 8(sp)
  sw s2, 12(sp)
  sw s3, 16(sp)
  sw s4, 20(sp)

  mv s0, a0
  mv s1, a1
  mv s2, a2
  mv s3, a3
  mv s4, a7

  la t2, fireball.position_map
  srai t0, s0, 3
  slli t0, t0, 1
  srai t1, s1, 3
  slli t1, t1, 6
  add t0, t0, t1
  add t0, t0, t2

  lb t1, 0(t0)
  bnei t1, 3, fireball.interaction.continue
  j fireball.interaction.start_destroy

fireball.interaction.continue:
  addi t1, t1, -1
  sb t1, 0(t0)
  lb t1, 1(t0)
  sub t1, t1, s3
  sb t1, 1(t0)

  srai t0, s2, 3
  add s0, s0, s3
  add s1, s1, t0

  blt s0, zero, fireball.interaction.start_destroy 
  bgei s0, 240, fireball.interaction.start_destroy 

  bgei s2, 16, fireball.interaction.no_speed_change
  addi s2, s2, 1
  sw s2, 12(s4)

fireball.interaction.no_speed_change:

  sw s0, 4(s4)
  sw s1, 8(s4)
  
  addi t0, s0, 8
  addi t1, s1, -8
  srai t0, t0, 4
  srai t1, t1, 4
  slli t1, t1, 4
  la t3, collision_boxes
  add t0, t0, t1
  add t0, t0, t3

  blt s2, zero, fireball.collision_check.horizontal

  lb t1, 16(t0)
  beq t1, zero, fireball.collision_check.horizontal

  li s2, -16
  sw s2, 12(s4)
  addi s1, s1, -4
  sw s1, 8(s4)
  j fireball.no_collision

fireball.collision_check.horizontal:

  bge s3, zero, fireball.collision_check.right

  addi t0, s0, -8
  srai t0, t0, 4
  srai t1, s1, 4
  slli t1, t1, 4
  add t0, t0, t1
  add t0, t0, t3
  lb t1, 0(t0)
  beq t1, zero, fireball.no_collision
  j fireball.interaction.start_destroy

fireball.collision_check.right:
  addi t0, s0, 16
  srai t0, t0, 4
  srai t1, s1, 4
  slli t1, t1, 4
  add t0, t0, t1
  add t0, t0, t3
  lb t1, 0(t0)
  beq t1, zero, fireball.no_collision
  j fireball.interaction.start_destroy

fireball.interaction.start_destroy:
  lw t0, fireball.count
  addi t0, t0, -1
  set.w t0, fireball.count
  srai t0, s0, 3
  slli t0, t0, 1
  srai t1, s1, 3
  slli t1, s1, 6
  add t0, t0, t1
  add t0, t0, t2
  sb zero, 0(t0)
  sb zero, 1(t0)

  la t0, fireball.interaction.destroy
  sw t0, 0(s4)
  sw zero, 12(s4)
  j fireball.interaction.return

fireball.no_collision:
  srai t0, s0, 3
  slli t0, t0, 1
  srai t1, s1, 3
  slli t1, t1, 6
  add t0, t0, t1
  add t0, t0, t2

  lb t1, 0(t0)
  addi t1, t1, 1
  sb t1, 0(t0)
  lb t1, 1(t0)
  add t1, t1, s3
  sb t1, 1(t0)

  la a0, Sprites.Mario.Fireball.fireball
  li a1, 3
  mv a2, s0 
  mv a3, s1 
  jal graphics.clear_image

  lw t1, frame_count
  andi t1, t1, 7
  la a0, Sprites.Mario.Fireball.fireball
  blti t1, 2, fireball.show
  la a0, Sprites.Mario.Fireball.fireball2
  blti t1, 4, fireball.show
  la a0, Sprites.Mario.Fireball.fireball3
  blti t1, 6, fireball.show
  la a0, Sprites.Mario.Fireball.fireball4
 
fireball.show:
  li a1, 3
  mv a2, s0 
  mv a3, s1 
  jal graphics.load_image

  addi a0, s0, -2
  addi a1, s1, -2
  li a2, 20
  li a3, 20
  jal graphics.show_area

fireball.interaction.return:
  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  lw s4, 20(sp)
  addi sp, sp, 24
  jr ra
  
fireball.interaction.destroy:
  addi sp, sp, -20
  sw ra, 0(sp)
  sw s0, 4(sp)
  sw s1, 8(sp)
  sw s2, 12(sp)
  sw s3, 16(sp)

  mv s0, a0
  mv s1, a1
  mv s2, a2
  mv s3, a7

  addi s2, s2, 1
  sw s2, 12(s3)

  la a0, Sprites.Mario.Fireball.explosion1
  li a1, 3
  mv a2, s0
  mv a3, s1
  jal graphics.clear_image

  la a0, Sprites.Mario.Fireball.explosion1
  blti s2, 2, fireball.interaction.destroy.show
  la a0, Sprites.Mario.Fireball.explosion2
  blti s2, 4, fireball.interaction.destroy.show
  la a0, Sprites.Mario.Fireball.explosion3
  blti s2, 6, fireball.interaction.destroy.show
  mv a0, s3
  jal interactions.remove

  mv a0, s0
  mv a1, s1
  li a2, 16
  li a3, 16
  jal graphics.show_area

  j fireball.interaction.destroy.return

fireball.interaction.destroy.show:
  li a1, 3
  mv a2, s0
  mv a3, s1
  jal graphics.load_image

  mv a0, s0
  mv a1, s1
  li a2, 16
  li a3, 16
  jal graphics.show_area
  
fireball.interaction.destroy.return:
  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  addi sp, sp, 20
  jr ra
