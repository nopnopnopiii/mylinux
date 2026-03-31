obj-$(CONFIG_HW_HML_TRANS_PROTO) += htp.o 
obj-$(CONFIG_HW_HML_TRANS_PROTO) += state/htp_state.o state/htp_state_close.o state/htp_state_established.o state/htp_state_fin_wait1.o state/htp_state_fin_wait2.o state/htp_state_last_ack.o state/htp_state_listen.o state/htp_state_syn_sent.o
obj-$(CONFIG_HW_HML_TRANS_PROTO) += addr_mgr/htp_addr.o
obj-$(CONFIG_HW_HML_TRANS_PROTO) += conn_mgr/htp_conn.o conn_mgr/htp_send.o conn_mgr/htp_recv.o
obj-$(CONFIG_HW_HML_TRANS_PROTO) += pkt_process/htp_packet.o
obj-$(CONFIG_HW_HML_TRANS_PROTO) += sock_mgr/htp_sock_manager.o sock_mgr/htp_sock_opt.o sock_mgr/htp_sock.o sock_mgr/htp_sock_cookie.o
obj-$(CONFIG_HW_HML_TRANS_PROTO) += sub_protocol/htp_fltp.o
obj-$(CONFIG_HW_HML_TRANS_PROTO) += timer_mgr/connect/htp_connect_timer.o timer_mgr/keepalive/htp_kle_timer.o timer_mgr/htp_timer.o
obj-$(CONFIG_HW_HML_TRANS_PROTO) += trans_mgr/htp_trans.o

ccflags-y += -I$(srctree)/net/htp/
ccflags-y += -I$(srctree)/drivers/hwnet/fltp