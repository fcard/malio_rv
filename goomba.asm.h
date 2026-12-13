.text
goomba.interaction:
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

  lw t0, fireball.count
  beq t0, zero, goomba.not_hit_by_fireball
  la t2, fireball.position_map
  addi t0, s0, -8
  addi t1, s1, -8
  srai t0, t0, 3
  slli t0, t0, 1
  srai t1, t1, 3
  slli t1, t1, 6
  add t0, t0, t1
  add t0, t0, t2

  lb t1, 0(t0)
  beqi t1, 1, goomba.hit_by_fireball_nw
  beqi t1, 2, goomba.hit_by_fireball_nw
  lb t1, 2(t0)
  beqi t1, 1, goomba.hit_by_fireball_ne
  beqi t1, 2, goomba.hit_by_fireball_ne
  lb t1, 64(t0)
  beqi t1, 1, goomba.hit_by_fireball_sw
  beqi t1, 2, goomba.hit_by_fireball_sw
  lb t1, 66(t0)
  beqi t1, 1, goomba.hit_by_fireball_se
  beqi t1, 2, goomba.hit_by_fireball_se
  j goomba.not_hit_by_fireball

goomba.hit_by_fireball_nw:
  li t1, 3
  sb t1, 0(t0)
  lb t1, 1(t0)
  j goomba.hit_by_fireball

goomba.hit_by_fireball_ne:
  li t1, 3
  sb t1, 2(t0)
  lb t1, 3(t0)
  j goomba.hit_by_fireball

goomba.hit_by_fireball_sw:
  li t1, 3
  sb t1, 64(t0)
  lb t1, 65(t0)
  j goomba.hit_by_fireball

goomba.hit_by_fireball_se:
  li t1, 3
  sb t1, 66(t0)
  lb t1, 67(t0)

goomba.hit_by_fireball:
  srai t1, t1, 1
  sw t1, 16(s4)
  la t0, goomba.interaction.destroy_bounce
  sw t0, 0(s4)
  li t0, -24
  sw t0, 12(s4)
  j goomba.show
  

goomba.not_hit_by_fireball:
  la a0, Sprites.Enemies.Goomba1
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
  bgei t0, 256, goomba.no_mario
  lw t0, mario.speed_y
  beq zero, t0, goomba.deal_damage 

  lw t0, mario.y
  addi t0, t0, 16
  bge t0, s1, goomba.deal_damage 

  li t0, -24
  set.w t0, mario.speed_y

  li t0, 1
  set.w t0, return_to_loop_start

  la t0, goomba.interaction.destroy
  sw t0, 0(s4)
  li t0, 32
  sw t0, 12(s4)
  j goomba.show

goomba.deal_damage:
  lw t0, mario.invulnerability
  blt zero, t0, goomba.no_mario

  lw t0, mario.big
  bne t0, zero, goomba.deal_damage.big

  li t0, 400
  set.w t0, mario.death_frame

  set.w zero, mario.speed_x
  set.w zero, mario.speed_y

  li t0, 1
  set.w t0, return_to_loop_start
  j goomba.show

goomba.deal_damage.big:
  li t0, 66
  set.w t0, mario.shrink_frame

  li t0, 300
  set.w t0, mario.invulnerability

  li t0, 1
  set.w t0, return_to_loop_start

  neg s3, s3
  sw s3, 16(s4) 

goomba.no_mario:
  add t0, s0, s3
  blt t0, zero, goomba.screen_left_extreme
  bgei t0, 240, goomba.screen_right_extreme
  j goomba.jumping_falling

goomba.screen_left_extreme:
goomba.screen_right_extreme:
  neg s3, s3
  sw s3, 16(s4) 

goomba.jumping_falling:
  blt s2, zero, goomba.jumping_falling.yes
  addi t1, s0, 8
  srai t1, t1, 4
  srai t2, s1, 4
  addi t2, t2, 1
  slli t2, t2, 4
  la t0, collision_boxes
  add t0, t0, t1
  add t0, t0, t2
  lb  t0, 0(t0)
  bne t0, zero, goomba.ground
  j goomba.jumping_falling.yes

goomba.jumping_falling.yes:
  bgei s2, 32, goomba.jumping_falling.no_speed_change
  addi s2, s2, 1
  sw s2, 12(s4)
  lw t0, frame_count
  andi t0, t0, 1
  bne t0, zero, goomba.jumping_falling.no_speed_change
  add s0, s0, s3

goomba.jumping_falling.no_speed_change:
  srai t0, s2, 3
  add s1, s1, t0
  sw s1, 8(s4) 
  j goomba.show

goomba.ground:
  mv s2, zero
  sw s2, 12(s4)
  add s0, s0, s3

goomba.show:
  lw t0, frame_count
  andi t0, t0, 15
  la a0, Sprites.Enemies.Goomba1
  blti t0, 8, goomba.show.no_change
  la a0, Sprites.Enemies.Goomba2
goomba.show.no_change:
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

goomba.interaction.move.return:
  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  lw s4, 20(sp)
  addi sp, sp, 24
  jr ra

goomba.interaction.destroy:
  addi sp, sp, -20
  sw ra, 0(sp)
  sw s0, 4(sp)
  sw s1, 8(sp)
  sw s2, 12(sp)
  sw s3, 16(sp)

  mv s0, a7
  mv s1, a0
  mv s2, a1
  mv s3, a2

  la a0, Sprites.Enemies.Goomba3
  li a1, 3
  mv a2, s1
  mv a3, s2
  jal graphics.clear_image

  beq s3, zero, goomba.interaction.destroy.finish
  addi s3, s3, -1
  sw s3, 12(s0)

  la a0, Sprites.Enemies.Goomba3
  li a1, 3
  mv a2, s1
  mv a3, s2
  jal graphics.load_image
  j goomba.interaction.destroy.return

goomba.interaction.destroy.finish:
  mv a0, s0
  jal interactions.remove

goomba.interaction.destroy.return:
  mv a0, s1
  mv a1, s2
  li a2, 16
  li a3, 16
  jal graphics.show_area

  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  addi sp, sp, 20
  jr ra
  
goomba.interaction.destroy_bounce:
  addi sp, sp, -24
  sw ra, 0(sp)
  sw s0, 4(sp)
  sw s1, 8(sp)
  sw s2, 12(sp)
  sw s3, 16(sp)
  sw s4, 20(sp)

  mv s0, a7
  mv s1, a0
  mv s2, a1
  mv s3, a2
  mv s4, a3

  la a0, Sprites.Enemies.Goomba1
  li a1, 3
  mv a2, s1
  mv a3, s2
  jal graphics.clear_image

  add s1, s1, s4
  srai t0, s3, 3
  add s2, s2, t0

  bgei s2, 256, goomba.interaction.destroy_bounce.finish
  blti s1, -15, goomba.interaction.destroy_bounce.finish
  bgei s1, 256, goomba.interaction.destroy_bounce.finish

  bgei s3, 16, goomba.interaction.destroy_bounce.no_speed_change
  addi s3, s3, 1
goomba.interaction.destroy_bounce.no_speed_change:
  sw s1, 4(s0)
  sw s2, 8(s0)
  sw s3, 12(s0)

  la a0, Sprites.Enemies.Goomba1
  li a1, 3
  mv a2, s1
  mv a3, s2
  jal graphics.load_image_downup
  j goomba.interaction.destroy_bounce.return

goomba.interaction.destroy_bounce.finish:
  mv a0, s0
  jal interactions.remove

goomba.interaction.destroy_bounce.return:
  sub a0, s1, s4
  srai t0, s3, 3
  sub a1, s2, t0
  addi a0, a0, -2
  addi a1, a1, -2
  li a2, 20
  li a3, 20
  jal graphics.show_area

  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  lw s4, 20(sp)
  addi sp, sp, 24
  jr ra
  
  
