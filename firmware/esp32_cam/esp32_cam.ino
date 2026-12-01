#include "esp_camera.h"
#include <WiFi.h>
#include "esp_http_server.h"

// AI Thinker ESP32-CAM pin map
const char* WIFI_SSID="YOUR_WIFI_NAME";
const char* WIFI_PASSWORD="YOUR_WIFI_PASSWORD";
#define PWDN_GPIO_NUM 32
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM 0
#define SIOD_GPIO_NUM 26
#define SIOC_GPIO_NUM 27
#define Y9_GPIO_NUM 35
#define Y8_GPIO_NUM 34
#define Y7_GPIO_NUM 39
#define Y6_GPIO_NUM 36
#define Y5_GPIO_NUM 21
#define Y4_GPIO_NUM 19
#define Y3_GPIO_NUM 18
#define Y2_GPIO_NUM 5
#define VSYNC_GPIO_NUM 25
#define HREF_GPIO_NUM 23
#define PCLK_GPIO_NUM 22

static httpd_handle_t stream_httpd=NULL;
static const char* CONTENT_TYPE="multipart/x-mixed-replace;boundary=frame";
static const char* BOUNDARY="\r\n--frame\r\n";
static const char* PART="Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n";
static esp_err_t stream_handler(httpd_req_t* req){
  esp_err_t res=httpd_resp_set_type(req,CONTENT_TYPE);
  if(res!=ESP_OK)return res;
  while(true){
    camera_fb_t* fb=esp_camera_fb_get();
    if(!fb)return ESP_FAIL;
    char part_buf[64];
    res=httpd_resp_send_chunk(req,BOUNDARY,strlen(BOUNDARY));
    if(res==ESP_OK){size_t len=snprintf(part_buf,sizeof(part_buf),PART,fb->len);res=httpd_resp_send_chunk(req,part_buf,len);}
    if(res==ESP_OK)res=httpd_resp_send_chunk(req,(const char*)fb->buf,fb->len);
    esp_camera_fb_return(fb);
    if(res!=ESP_OK)break;
  }
  return res;
}
void startCameraServer(){
  httpd_config_t config=HTTPD_DEFAULT_CONFIG();config.server_port=81;
  httpd_uri_t uri={.uri="/stream",.method=HTTP_GET,.handler=stream_handler,.user_ctx=NULL};
  if(httpd_start(&stream_httpd,&config)==ESP_OK)httpd_register_uri_handler(stream_httpd,&uri);
}
void setup(){
  Serial.begin(115200);
  camera_config_t c;
  c.ledc_channel=LEDC_CHANNEL_0;c.ledc_timer=LEDC_TIMER_0;
  c.pin_d0=Y2_GPIO_NUM;c.pin_d1=Y3_GPIO_NUM;c.pin_d2=Y4_GPIO_NUM;c.pin_d3=Y5_GPIO_NUM;
  c.pin_d4=Y6_GPIO_NUM;c.pin_d5=Y7_GPIO_NUM;c.pin_d6=Y8_GPIO_NUM;c.pin_d7=Y9_GPIO_NUM;
  c.pin_xclk=XCLK_GPIO_NUM;c.pin_pclk=PCLK_GPIO_NUM;c.pin_vsync=VSYNC_GPIO_NUM;c.pin_href=HREF_GPIO_NUM;
  c.pin_sccb_sda=SIOD_GPIO_NUM;c.pin_sccb_scl=SIOC_GPIO_NUM;c.pin_pwdn=PWDN_GPIO_NUM;c.pin_reset=RESET_GPIO_NUM;
  c.xclk_freq_hz=20000000;c.pixel_format=PIXFORMAT_JPEG;c.frame_size=FRAMESIZE_VGA;c.jpeg_quality=12;c.fb_count=2;
  esp_err_t err=esp_camera_init(&c);
  if(err!=ESP_OK){Serial.printf("Camera init failed: 0x%x\n",err);return;}
  WiFi.mode(WIFI_STA);WiFi.begin(WIFI_SSID,WIFI_PASSWORD);
  while(WiFi.status()!=WL_CONNECTED){delay(500);Serial.print(".");}
  Serial.println();Serial.print("Camera IP: ");Serial.println(WiFi.localIP());
  Serial.print("Stream: http://");Serial.print(WiFi.localIP());Serial.println(":81/stream");
  startCameraServer();
}
void loop(){delay(1000);}