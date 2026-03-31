# SPDX-License-Identifier: GPL-2.0-only

obj-$(CONFIG_SECURITY_SELINUX) += sel.o

sel-y := hashtab.o symtab.o ebitmap.o conditional.o

ccflags-y += -I$(srctree)/arch/liblinux/include/liblinux/ss -I$(srctree)/security/selinux -I$(srctree)/security/selinux/include  -I$(srctree)/security/selinux/ss

$(addprefix $(obj)/,$(sel-y)): $(obj)/flask.h

quiet_cmd_flask = GEN     $(obj)/flask.h $(obj)/av_permissions.h
      cmd_flask = scripts/selinux/genheaders/genheaders $(obj)/flask.h $(obj)/av_permissions.h

targets += flask.h av_permissions.h
$(obj)/flask.h: $(srctree)/security/selinux/include/classmap.h FORCE
	$(call if_changed,flask)
