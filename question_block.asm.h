.text
question_block.interaction:
  lbu t0, 0(a3)
  beqi t0, 3, question_block.interaction.animate
  beqi t0, 4, question_block.interaction.animate
  beqi t0, 5, question_block.interaction.bounce_start
  beqi t0, 6, question_block.interaction.bounce_start
  jr ra

question_block.interaction.bounce_start:
  la t0, question_block.interaction.bounce
  sw t0, 0(a7)
  mv a2, zero
  j question_block.interaction.bounce

question_block.interaction.animate:
  addi sp, sp, -20
  sw ra, 0(sp)
  sw s0, 4(sp)
  sw s1, 8(sp)
  sw s2, 12(sp)
  sw s3, 16(sp)

  mv s0, a0
  mv s1, a1
  mv s2, a7
  mv s3, a2

  lw t0, frame_count
  li t1, 48
  rem t0, t0, t1

  blti t0, 12, question_block.interaction.animate.frame1
  blti t0, 24, question_block.interaction.animate.frame2
  blti t0, 36, question_block.interaction.animate.frame3
  la a0, Sprites.question_block2
  j question_block.interaction.animate.show

question_block.interaction.animate.frame1:
  la a0, Sprites.question_block
  j question_block.interaction.animate.show

question_block.interaction.animate.frame2:
  la a0, Sprites.question_block2
  j question_block.interaction.animate.show

question_block.interaction.animate.frame3:
  la a0, Sprites.question_block3

question_block.interaction.animate.show:
  beq s3, a0, question_block.interaction.animate.return
  sw a0, 12(s2)
  li a1, 1
  mv a2, s0
  mv a3, s1
  jal graphics.load_image

  mv a0, s0
  mv a1, s1
  li a2, 16
  li a3, 16
  jal graphics.show_area

question_block.interaction.animate.return:
  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  addi sp, sp, 20
  jr ra

question_block.interaction.bounce:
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

  beqi s2, 15, question_block.interaction.bounce.finish
  andi t0, s2, 1
  beq t0, zero, question_block.interaction.bounce.next

  la a0, Sprites.question_block_empty
  li a1, 1
  mv a2, s0
  mv a3, s1
  jal graphics.clear_image

  blti s2, 7, question_block.interaction.bounce.mv_up
  bgei s2, 9, question_block.interaction.bounce.mv_down
  j question_block.interaction.bounce.show

question_block.interaction.bounce.mv_down:
  addi s1, s1, 1
  j question_block.interaction.bounce.show
  
question_block.interaction.bounce.mv_up:
  addi s1, s1, -1

question_block.interaction.bounce.show:
  la a0, Sprites.question_block_empty
  li a1, 1
  mv a2, s0
  mv a3, s1
  jal graphics.load_image

  mv a0, s0
  addi a1, s1, -1
  li a2, 18
  li a3, 16
  jal graphics.show_area

  sw s1, 8(s3)
  j question_block.interaction.bounce.next
  
question_block.interaction.bounce.finish:
  mv a0, s3
  jal interactions.remove
  j question_block.interaction.bounce.return

question_block.interaction.bounce.next:
  addi s2, s2, 1
  sw s2, 12(s3)

question_block.interaction.bounce.return:
  lw ra, 0(sp)
  lw s0, 4(sp)
  lw s1, 8(sp)
  lw s2, 12(sp)
  lw s3, 16(sp)
  addi sp, sp, 20
  jr ra

