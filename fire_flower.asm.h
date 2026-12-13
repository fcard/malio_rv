.data
fire_flower.sprites:
  .word Sprites.PowerUps.flower1
  .word Sprites.PowerUps.flower2
  .word Sprites.PowerUps.flower3
  .word Sprites.PowerUps.flower4

.text
fire_flower.interaction:
  blti a2, 16, fire_flower.interaction.create
  la t0, fire_flower.interaction.move
  sw t0, 0(a7)
  sw zero, 12(a7)
  mv a2, zero
  j fire_flower.interaction.move

fire_flower.interaction.create:
  lw t0, frame_count
  andi t0, t0, 1
  beq t0, zero, fire_flower.interaction.create.return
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

  la a0, Sprites.PowerUps.flower1
  li a1, 3
  mv a2, s0
  mv a3, s1
  mv a4, s2
  li a5, 16
  jal graphics.clear_image_partial

  addi s1, s1, -1
  addi s2, s2, 1 

  lw t0, frame_count
  andi t0, t0, 15
  srai t0, t0, 2
  slli t0, t0, 2
  la a0, fire_flower.sprites
  add a0, a0, t0
  lw a0, 0(a0)
  li a1, 3
  mv a2, s0
  mv a3, s1
  mv a4, s2
  li a5, 16
  jal graphics.load_image_partial

  mv a0, s0
  mv a1, s1
  mv a2, s2
  li a3, 16
  jal graphics.show_area

  sw s1, 8(s3)
  sw s2, 12(s3)

  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  addi sp, sp, 20
fire_flower.interaction.create.return:
  jr ra

fire_flower.interaction.move:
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

  la a0, Sprites.PowerUps.flower1 
  li a1, 3
  mv a2, s0
  mv a3, s1
  jal graphics.clear_image

  lw t0, mario.x
  lw t1, mario.y
  addi t1, t1, 16
  sub t0, s0, t0
  sub t1, s1, t1
  mul t0, t0, t0
  mul t1, t1, t1
  add t0, t0, t1
  bgei t0, 256, fire_flower.no_mario

  mv a0, s0
  mv a1, s1
  li a2, 16
  li a3, 16
  jal graphics.show_area

  li t0, 66
  set.w t0, mario.grow_frame

  li t0, 1
  set.w t0, return_to_loop_start

  la t0, fire_flower.interaction.destroy
  sw t0, 0(s4)
  j fire_flower.interaction.move.return
  

fire_flower.no_mario:
fire_flower.jumping_falling:
  blt s2, zero, fire_flower.jumping_falling.yes
  addi t1, s0, 8 
  srai t1, t1, 4
  srai t2, s1, 4
  addi t2, t2, 1
  slli t2, t2, 4
  la t0, collision_boxes
  add t0, t0, t1
  add t0, t0, t2
  lb  t0, 0(t0)
  bne t0, zero, fire_flower.ground
  j fire_flower.jumping_falling.yes

fire_flower.jumping_falling.yes:
  bgei s2, 32, fire_flower.jumping_falling.no_speed_change
  addi s2, s2, 1
  sw s2, 12(s4)
  lw t0, frame_count
  andi t0, t0, 1
  bne t0, zero, fire_flower.jumping_falling.no_speed_change

fire_flower.jumping_falling.no_speed_change:
  srai t0, s2, 3
  add s1, s1, t0
  sw s1, 8(s4) 
  j fire_flower.show

fire_flower.ground:
  mv s2, zero
  sw s2, 12(s4)

fire_flower.show:
  lw t0, frame_count
  andi t0, t0, 15
  srai t0, t0, 2
  slli t0, t0, 2
  la a0, fire_flower.sprites
  add a0, a0, t0
  lw a0, 0(a0)
  li a1, 3
  mv a2, s0
  mv a3, s1
  jal graphics.load_image

  addi a0, s0, -2
  addi a1, s1, -4
  li a2, 24
  li a3, 20
  jal graphics.show_area

  sw s0, 4(s4)

fire_flower.interaction.move.return:
  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  lw s4, 20(sp)
  addi sp, sp, 24
  jr ra

fire_flower.interaction.destroy:
  addi sp, sp, -8
  sw ra, 0(sp)
  sw s0, 4(sp)

  mv s0, a7

  mv a2, a0
  mv a3, a1
  la a0, Sprites.PowerUps.flower1 
  li a1, 3
  jal graphics.clear_image

  mv a0, s0
  jal interactions.remove

  lw ra, 0(sp)
  lw s0, 4(sp)
  addi sp, sp, 8
  jr ra


