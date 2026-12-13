.data
interaction_last_removed: .word 0
interaction_last: .word 0
interactions: .space 640

.text
interactions.add:
  lw t0, interaction_last
  addi t1, t0, 1
  set.w(t1, interaction_last)
  la t1, interactions
  li t2, 20
  mul t0, t0, t2
  add t0, t1, t0
  sw a7, 0(t0)
  sw a0, 4(t0)
  sw a1, 8(t0)
  sw a2, 12(t0)
  sw a3, 16(t0)
  jr ra

interactions.remove:
  set.w(a0, interaction_last_removed)

interactions.remove.loop:
  lw t0, 20(a0)
  beq t0, zero, interactions.remove.return
  lw t1, 24(a0)
  lw t2, 28(a0)
  lw t3, 32(a0)
  lw t4, 36(a0)
  sw t0, 0(a0)
  sw t1, 4(a0)
  sw t2, 8(a0)
  sw t3, 12(a0)
  sw t4, 16(a0)
  addi a0, a0, 20
  j interactions.remove.loop
interactions.remove.return:
  sw zero, 0(a0)
  sw zero, 4(a0)
  sw zero, 8(a0)
  sw zero, 12(a0)
  sw zero, 16(a0)
  lw t0, interaction_last
  addi t0, t0, -1
  set.w(t0, interaction_last)
  jr ra

