/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define tcp_send_finack main_0207cd6c_usa_typed
#define no_need_inq main_0207ccc8_usa_typed
#define dt_rst main_0207d5e4_usa_typed
#define tcp_send_ack main_0207cd58_usa_typed
#define tcp_send_handshake target_0207cce4
#define get_targetip target_0207b504
#define inq_arpcache target_0207b9d0
#define find_socket target_0207cbe0
#define OS_WakeupThreadDirect target_020934dc
#define OS_YieldThread target_02093548
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

extern int get_targetip();
extern int inq_arpcache();
extern int find_socket();
extern int tcp_send_handshake();
extern int OS_WakeupThreadDirect();
extern int OS_YieldThread();

int  tcp_send_finack(int a1, int a2)
{
  return tcp_send_handshake(a1, 17, a2);
}

int  no_need_inq(int a1)
{
  int v1; 

  v1 = get_targetip(a1);
  if ( v1 != 0 )
    return inq_arpcache(v1);
  else
    return 1;
}

int  dt_rst(int a1, int a2)
{
  int result; 
  int v3; 

  result = find_socket(a1, a2);
  v3 = result;
  if ( result != 0 )
  {
    OS_YieldThread();
    *(u8 *)(v3 + 8) = 0;
    result = *(u32 *)(v3 + 4) - 1;
    if ( (unsigned int)result <= 1 )
    {
      *(u32 *)(v3 + 4) = 0;
      return OS_WakeupThreadDirect(*(u32 *)v3);
    }
  }
  return result;
}

int  tcp_send_ack(int a1, int a2)
{
  return tcp_send_handshake(a1, 16, a2);
}

