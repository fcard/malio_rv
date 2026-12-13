.data
brick_fragments:
  .word Sprites.brick_fragment1
  .word Sprites.brick_fragment2
  .word Sprites.brick_fragment3
  .word Sprites.brick_fragment4
 
.text
brick.interaction:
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
  
  beqi(s2, 15, brick.interaction.finish)
  andi t0, s2, 1
  beq t0, zero, brick.interaction.next

  la a0, Sprites.brick
  li a1, 1
  mv a2, s0
  mv a3, s1
  jal graphics.clear_image

  blti(s2, 7, brick.interaction.move_up)
  bgei(s2, 9, brick.interaction.move_down)
  j brick.interaction.show

brick.interaction.move_down:
  addi s1, s1, 1
  j brick.interaction.show
  
brick.interaction.move_up:
  addi s1, s1, -1

brick.interaction.show:
  la a0, Sprites.brick
  li a1, 1
  mv a2, s0
  mv a3, s1
  jal graphics.load_image

  mv a0, s0
  addi a1, s1, -1
  li a2, 18
  li a3, 16
  call graphics.show_area

  sw s1, 8(s3)
  j brick.interaction.next
  
brick.interaction.finish:
  mv a0, s3
  call interactions.remove
  j brick.interaction.return

brick.interaction.next:
  addi s2, s2, 1
  sw s2, 12(s3)

brick.interaction.return:
  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  addi sp, sp, 20
  jr ra

brick.interaction.break:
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
  
  la a0, Sprites.brick
  li a1, 1
  mv a2, s0
  mv a3, s1
  jal graphics.clear_image

  mv a0, s0
  mv a1, s1
  li a2, 16
  li a3, 16
  jal graphics.show_area

  mv a0, s3
  call interactions.remove

  la a7, brick.interaction.fragment
  addi a0, s0, 4
  addi a1, s1, -4
  li a2, -24
  li a3, 1
  call interactions.add

  la a7, brick.interaction.fragment
  addi a0, s0, -4
  addi a1, s1, -4
  li a2, -24
  li a3, -1
  call interactions.add

  la a7, brick.interaction.fragment
  addi a0, s0, 4
  addi a1, s1, 4
  li a2, 0
  li a3, 1
  jal interactions.add

  la a7, brick.interaction.fragment
  addi a0, s0, -4
  addi a1, s1, 4
  li a2, 0
  li a3, -1
  call interactions.add

  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  addi sp, sp, 20
  jr ra

brick.interaction.fragment:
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

  la a0, Sprites.brick_fragment1
  li a1, 3
  mv a2, s0
  mv a3, s1
  call graphics.clear_image

  add s0, s0, s3
  blt s0, zero, brick.interaction.fragment.finish
  bgei(s0, 248, brick.interaction.fragment.finish)

  srai t0, s2, 3
  add s1, s1, t0
  blt s1, zero, brick.interaction.fragment.finish
  bgei(s1, 248, brick.interaction.fragment.finish)

  bgei(s2, 24, brick.interaction.fragment.no_speed_change)
  addi s2, s2, 1

brick.interaction.fragment.no_speed_change:
  sw s0, 4(s4)
  sw s1, 8(s4)
  sw s2, 12(s4)

  la t0, brick_fragments
  lw t1, frame_count
  srai t1, t1, 2
  andi t1, t1, 3
  slli t1, t1, 2
  add t0, t0, t1
  lw a0, 0(t0)
  li a1, 3
  mv a2, s0
  mv a3, s1
  jal graphics.load_image

  addi a0, s0, -1
  mv a1, s1
  bge zero, s2, brick.interaction.fragment.neg_speed_y
  addi a1, s1, -3
brick.interaction.fragment.neg_speed_y:
  li a2, 11
  li a3, 10
  call graphics.show_area

  j brick.interaction.fragment.return

brick.interaction.fragment.finish:
  lw a0, 4(s4)
  lw a1, 8(s4)
  li a2, 8
  li a3, 8
  call graphics.show_area

  mv a0, s4
  call interactions.remove
  
brick.interaction.fragment.return:
  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  lw s4, 20(sp)
  addi sp, sp, 24
  jr ra

