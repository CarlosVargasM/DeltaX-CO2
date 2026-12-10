/* DeltaX CO2 Watch: portable measurement core, independent of hardware.
 * Proposed custom BLE packet, NOT the stock Wearfit protocol.
 * Bytes: 'D','X',1, sequence LE32, ppm LE16. Valid range 400..5000.
 * Hardware adapter must enforce authenticated/authorized pairing.
 */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#define DX_HISTORY 60
typedef struct {
 uint16_t ppm, min, max, alert_ppm, refresh_ms;
 uint16_t history[DX_HISTORY]; uint8_t count, next;
 uint32_t last_rx, last_draw, seq;
 bool valid, dirty, alarm_pending;
} dx_watch;
void dx_init(dx_watch *s, uint16_t refresh_ms, uint16_t alert_ppm) {
 memset(s,0,sizeof *s);
 s->refresh_ms=refresh_ms?refresh_ms:1000;
 s->alert_ppm=alert_ppm;
}
bool dx_configure(dx_watch *s, uint16_t refresh_ms, uint16_t alert_ppm) {
 if (!refresh_ms || alert_ppm<400 || alert_ppm>5000) return false;
 s->refresh_ms=refresh_ms; s->alert_ppm=alert_ppm; s->dirty=true; return true;
}
void dx_new_session(dx_watch *s) {
 s->valid=false;s->dirty=true;s->alarm_pending=false;s->count=0;s->next=0;
}
bool dx_receive(dx_watch *s,const uint8_t *p,size_t n,uint32_t now) {
 if (!p || n!=9 || p[0]!='D' || p[1]!='X' || p[2]!=1) return false;
 uint32_t seq=(uint32_t)p[3]|((uint32_t)p[4]<<8)|((uint32_t)p[5]<<16)|((uint32_t)p[6]<<24);
 uint16_t ppm=(uint16_t)(p[7]|((uint16_t)p[8]<<8));
 if(ppm<400 || ppm>5000) return false;
 if(s->valid && ((uint32_t)(seq-s->seq)==0 || (uint32_t)(seq-s->seq)>=0x80000000u)) return false;
 bool crossed=ppm>=s->alert_ppm && (!s->valid || s->ppm<s->alert_ppm);
 if(!s->valid) s->min=s->max=ppm;
 if(ppm<s->min)s->min=ppm;
 if(ppm>s->max)s->max=ppm;
 s->ppm=ppm;s->seq=seq;s->last_rx=now;s->valid=true;s->dirty=true;
 s->alarm_pending|=crossed;
 s->history[s->next]=ppm;s->next=(s->next+1)%DX_HISTORY;
 if(s->count<DX_HISTORY)s->count++;
 return true;
}
bool dx_stale(const dx_watch *s,uint32_t now,uint32_t timeout_ms){
 return !s->valid || (uint32_t)(now-s->last_rx)>=timeout_ms;
}
bool dx_draw_due(dx_watch *s,uint32_t now) {
 if(!s->dirty || (uint32_t)(now-s->last_draw)<s->refresh_ms)return false;
 s->last_draw=now;s->dirty=false;return true;
}
bool dx_take_alarm(dx_watch *s){bool a=s->alarm_pending;s->alarm_pending=false;return a;}
#ifdef DX_SELF_TEST
#include <assert.h>
#include <stdio.h>
int main(void){
 dx_watch s;dx_init(&s,1000,1000);
 uint8_t p[9]={'D','X',1,1,0,0,0,0xBC,0x02};
 assert(dx_stale(&s,0,5000));assert(dx_receive(&s,p,9,100));
 assert(s.ppm==700 && s.min==700 && s.max==700);
 assert(!dx_receive(&s,p,9,200));assert(!dx_draw_due(&s,999));assert(dx_draw_due(&s,1000));
 p[3]=2;p[7]=0xB0;p[8]=4;assert(dx_receive(&s,p,9,1100));
 assert(s.ppm==1200 && s.min==700 && s.max==1200 && s.count==2);
 assert(dx_take_alarm(&s));assert(!dx_take_alarm(&s));
 assert(dx_stale(&s,6100,5000));assert(dx_configure(&s,250,1500));
 assert(!dx_receive(&s,p,8,6200));dx_new_session(&s);assert(!s.valid);
 puts("DeltaX watch core: self-test passed");return 0;
}
#endif
