.section .rdata,"dr"
.globl g_page
.globl g_page_n
.globl g_langues
.globl g_langues_n
.globl g_vad
.globl g_vad_n
.balign 16
g_page: .incbin "page.html"
g_page_fin:
.balign 16
g_langues: .incbin "langues.txt"
g_langues_fin:
.balign 16
g_vad: .incbin "../wcpp/models/for-tests-silero-v6.2.0-ggml.bin"
g_vad_fin:
.balign 8
g_page_n: .quad g_page_fin-g_page
g_vad_n: .quad g_vad_fin-g_vad
g_langues_n: .quad g_langues_fin-g_langues
