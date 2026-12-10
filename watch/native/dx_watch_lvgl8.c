/* DeltaX CO2 Watch, LVGL 8 UI adapter. Compile this file instead of
 * dx_watch_core.c (included below). All calls must run on the UI thread.
 * Target BLE adapter must enqueue packets; no stock firmware commands here.
 */
#include "lvgl.h"
#include "dx_watch_core.c"
static struct {
 dx_watch data;
 lv_obj_t *root,*value,*state,*stats,*chart;
 lv_chart_series_t *series;
 uint32_t timeout;
 bool stale,shown;
} ui;
static void draw(uint32_t now) {
 bool stale=dx_stale(&ui.data,now,ui.timeout);
 if(stale) {
  lv_label_set_text(ui.value,"-- ppm");
  lv_label_set_text(ui.state,ui.data.valid?"SIN ACTUALIZAR":"SIN MEDICION");
 } else {
  lv_label_set_text_fmt(ui.value,"%u ppm",(unsigned)ui.data.ppm);
  lv_label_set_text(ui.state,ui.data.ppm>=ui.data.alert_ppm?"UMBRAL SUPERADO":"EN LINEA");
 }
 lv_obj_set_style_text_color(ui.value,lv_color_hex(stale?0x999999:(ui.data.ppm>=ui.data.alert_ppm?0xff604b:0xffd600)),0);
 if(ui.data.valid) lv_label_set_text_fmt(ui.stats,"MIN %u  MAX %u",(unsigned)ui.data.min,(unsigned)ui.data.max);
 else lv_label_set_text(ui.stats,"MIN --  MAX --");
 lv_chart_set_range(ui.chart,LV_CHART_AXIS_PRIMARY_Y,0,ui.data.valid&&ui.data.max>1000?ui.data.max:1000);
 for(unsigned i=0;i<DX_HISTORY;i++) {
  unsigned offset=DX_HISTORY-ui.data.count;
  unsigned start=(ui.data.next+DX_HISTORY-ui.data.count)%DX_HISTORY;
  lv_chart_set_value_by_id(ui.chart,ui.series,i,i<offset?LV_CHART_POINT_NONE:ui.data.history[(start+i-offset)%DX_HISTORY]);
 }
 lv_chart_refresh(ui.chart);
 ui.stale=stale;ui.shown=true;
}
void dx_screen_open(lv_obj_t *parent,uint16_t refresh_ms,uint16_t threshold,uint32_t timeout_ms) {
 memset(&ui,0,sizeof ui);
 dx_init(&ui.data,refresh_ms,threshold>=400&&threshold<=5000?threshold:1000);
 ui.timeout=timeout_ms?timeout_ms:10000;
 ui.root=lv_obj_create(parent);
 lv_obj_set_size(ui.root,lv_pct(100),lv_pct(100));
 lv_obj_set_style_bg_color(ui.root,lv_color_hex(0x080808),0);
 lv_obj_set_style_text_color(ui.root,lv_color_hex(0xffffff),0);
 lv_obj_set_style_pad_all(ui.root,6,0);
 lv_obj_set_flex_flow(ui.root,LV_FLEX_FLOW_COLUMN);
 lv_obj_set_flex_align(ui.root,LV_FLEX_ALIGN_SPACE_EVENLY,LV_FLEX_ALIGN_CENTER,LV_FLEX_ALIGN_CENTER);
 lv_obj_clear_flag(ui.root,LV_OBJ_FLAG_SCROLLABLE);
 lv_obj_t *heading=lv_label_create(ui.root);lv_label_set_text(heading,"DeltaX | CO2");
 /* Heading is a placeholder until the official logo asset is integrated. */
 ui.value=lv_label_create(ui.root);
#if LV_FONT_MONTSERRAT_32
 lv_obj_set_style_text_font(ui.value,&lv_font_montserrat_32,0);
#endif
 ui.state=lv_label_create(ui.root);
 ui.chart=lv_chart_create(ui.root);
 lv_obj_set_size(ui.chart,lv_pct(94),lv_pct(30));
 lv_obj_set_style_bg_color(ui.chart,lv_color_hex(0x151515),0);
 lv_chart_set_type(ui.chart,LV_CHART_TYPE_LINE);
 lv_chart_set_point_count(ui.chart,DX_HISTORY);
 ui.series=lv_chart_add_series(ui.chart,lv_color_hex(0xffd600),LV_CHART_AXIS_PRIMARY_Y);
 ui.stats=lv_label_create(ui.root);
 draw(0);
}
bool dx_screen_packet(const uint8_t *p,size_t len,uint32_t now) {
 return ui.root&&dx_receive(&ui.data,p,len,now);
}
bool dx_screen_configure(uint16_t refresh_ms,uint16_t alert_ppm) {
 return ui.root&&dx_configure(&ui.data,refresh_ms,alert_ppm);
}
void dx_screen_session(void) {if(ui.root)dx_new_session(&ui.data);}
bool dx_screen_tick(uint32_t now) {
 if(!ui.root)return false;
 bool due=dx_draw_due(&ui.data,now);
 if(!ui.shown||due||ui.stale!=dx_stale(&ui.data,now,ui.timeout))draw(now);
 return dx_take_alarm(&ui.data); /* board adapter drives vibration */
}
void dx_screen_close(void) {if(ui.root)lv_obj_del(ui.root);memset(&ui,0,sizeof ui);}
