#include "mainserver.h"
#include <WiFi.h>
#include <WebServer.h>

#include "ArduinoJson.h"

String ssid;
String password;

String wifi_ssid;
String wifi_password;
String coreiot_token;
String coreiot_server;
int coreiot_port;

lightState currentLightState;
bool led1_state = currentLightState.blinkState;
bool led2_state = currentLightState.neoState;
bool isAPMode = true;

WebServer server(80);

unsigned long connect_start_ms = 0;
bool connecting = false;


String mainPage()
{
  // sensorData copy;
  lightState currentLightState;

  // if (xQueueReceive(pressQueue, &copy, 0) == pdPASS) {
  //   // Successfully received data from the queue
  //   // glob_sensorData = copy;
  //   // Serial.println("queue to mainPage received");
  //   xQueueSend(pressQueue, &copy, 0);
  // }
  if (xQueueReceive(lightStateCmd, &currentLightState, 0) == pdPASS) {
    // Successfully received data from the queue
    // glob_sensorData = copy;
    xQueueSend(lightStateCmd, &currentLightState, 0);
  }
  // float temperature = copy.temperature;
  // float humidity = copy.humidity;
  // float light = copy.light;
  // float temperature = glob_temperature;
  // float humidity = glob_humidity;
  // String led1 = led1_state ? "ON" : "OFF";
  // String led2 = led2_state ? "ON" : "OFF";

  String led1 = currentLightState.blinkState ? "ON" : "OFF";
  String led2 = currentLightState.neoState ? "ON" : "OFF";

  return R"rawliteral(
    <!DOCTYPE html>
    <html lang="vi">
    <head>
      <meta charset="UTF-8" />
      <meta name="viewport" content="width=device-width, initial-scale=1.0"/>
      <title>ESP32 Dashboard</title>
      <style>
        body {
          font-family: "Segoe UI", Arial, sans-serif;
          background: #f2f3f5;
          color: #333;
          text-align: center;
          margin: 0;
          min-height: 100vh;
          display: flex;
          flex-direction: column;
          align-items: center;
          justify-content: center;
          padding: 20px;
        }
        .logo {
          width: 220px;
          height: 90px;
          border-radius: 20px;
          box-shadow: 0 4px 10px rgba(0,0,0,0.2);
          margin-bottom: 15px;
          background: #f2f3f5;
          object-fit: contain;
          padding: 10px 15px;
        }
        .container {
          background: linear-gradient(135deg, #1e90ff, #00bfff);
          padding: 25px 30px;
          border-radius: 16px;
          box-shadow: 0 4px 25px rgba(0,0,0,0.15);
          width: 100%;
          max-width: 980px;
          color: #fff;
          backdrop-filter: blur(6px);
        }
        h1 { font-size: 1.6em; margin: 8px 0 18px; }
        .top-controls { display:flex; gap:12px; justify-content:center; flex-wrap:wrap; margin-bottom:12px; }
        button {
          background: #00ffcc;
          color: #000;
          font-weight: bold;
          border: none;
          border-radius: 20px;
          padding: 8px 14px;
          cursor: pointer;
          transition: all 0.18s;
          font-size: 0.95em;
        }
        button:hover { transform: scale(1.03); }
        #settings { background:#f2f3f5; color:#007bff; font-weight:bold; }
        .gauges-container {
          display: flex;
          flex-wrap: wrap;
          gap: 18px;
          justify-content: center;
          margin-top: 12px;
        }


        .ai-banner {
          
  
          left: 50%;
          width: calc(2 * var(--gauge-card-width));   /* 2 × gauge-card */
          top: 18px;
          display: flex;
          gap:12px;
          align-items: center;
          justify-content: center;
          text-align: center;
          padding: 10px 16px;
          border-radius: 12px;
          background: rgba(255,255,255,0.12);
          box-shadow: 0 6px 20px rgba(0,0,0,0.12);
          backdrop-filter: blur(6px);
          z-index: 3;
          max-width: calc(100% - 48px);
          color: #fff;

          font-weight: 600;
          font-size: 16px;
        }
        .ai-banner .ai-title { font-weight:700; margin-right:6px; }
        .ai-text { font-size:0.95em; line-height:1.2; opacity:0.95; max-width:540px; text-align:left; white-space:pre-line; }



        .gauge-card {
          background: white;
          border-radius: 12px;
          box-shadow: 0 6px 16px rgba(0,0,0,0.08);
          padding: 18px;
          text-align: center;
          width: 300px;
          transition: transform .18s ease;
        }
        .gauge-card:hover { transform: translateY(-6px); }
        .gauge-title { font-weight:700; margin-bottom:8px; color:#333; }
        canvas.gauge {
          width: 260px;
          height: 140px; /* semicircle */
          display:block;
          margin: 0 auto 6px;
        }
        .gauge-value { font-size: 1.1em; font-weight:700; color:#333; }
        .sensors-inline { display:flex; gap:12px; justify-content:center; margin-top:12px; flex-wrap:wrap;}
        .sensor { background: rgba(255,255,255,0.06); padding:6px 10px; border-radius:10px; color:#eafbf6; font-weight:600; }
        @media (max-width:760px){
          .container { padding:18px; }
          .gauge-card { width: 90%; max-width:340px; }
        }

        .gauge-value { font-size: 1.1em; font-weight:700; color:#333; margin-bottom:6px;}
        .status-badge {
          display:inline-block;
          padding:6px 10px;
          border-radius:999px;
          font-weight:700;
          font-size:0.9em;
          color:#fff;
          margin-top:6px;
        }
        .status-cold { background:#4da6ff; }    /* blue */
        .status-normal { background:#32c971; }  /* green */
        .status-hot { background:#ff6b6b; }     /* red */

        .status-low { background:#4da6ff; }     /* blue */
        .status-medium { background:#f0b429; }  /* amber */
        .status-high { background:#ff6b6b; }    /* red */
      </style>
    </head>
    <body>


      <img src="/mobius.png" alt="Logo" class="logo" />

      <div class="container">
        <h1>📊 ESP32 Dashboard</h1>

        <div class="top-controls">
          <button onclick='toggleLED(1)'>💡 LED: <span id="l1">)rawliteral" + 
          String(led1) + R"rawliteral(</span></button>
          <button onclick='toggleLED(2)'>💡 NeoPixel: <span id="l2">)rawliteral" + 
          String(led2) + R"rawliteral(</span></button>
          <button id="settings" onclick="window.location='/settings'">⚙️ Cài đặt Wifi</button>
        </div>

        <div class="ai-banner" id="ai_banner">
          <div class="ai-title">🤖 AI Weather</div>
          <div id="ai_status" class="status-badge status-normal">NaN</div>
          <div id="ai_text" class="ai-text">Đang chờ dữ liệu...</div>
        </div>

        <div class="gauges-container">
          
          <div class="gauge-card">
            <div class="gauge-title">🌡️ Nhiệt độ</div>
            <canvas id="gauge_temp" class="gauge"></canvas>
            <div class="gauge-value"><span id="temp">--</span> &deg;C</div>
            <div id="temp_status" class="status-badge status-normal">--</div>
          </div>


          <div class="gauge-card">
            <div class="gauge-title">💧 Độ ẩm</div>
            <canvas id="gauge_humi" class="gauge"></canvas>
            <div class="gauge-value"><span id="hum">--</span> %</div>
            <div id="hum_status" class="status-badge status-medium">--</div>
          </div>

          <div class="gauge-card">
            <div class="gauge-title">🌞 Ánh sáng</div>
            <canvas id="gauge_light" class="gauge"></canvas>
            <div class="gauge-value"><span id="light">--</span> lx</div>
          </div>
        </div>

        <div class="sensors-inline" style="margin-top:14px;">
          <div class="sensor">Cập nhật mỗi 3s</div>
          <div class="sensor">ESP32</div>
        </div>
      </div>

      <script>
        // // Utility: draw semi-circle gauge on a canvas element

        // drawGauge: semicircle gauge that supports any numeric range (negative OK),
        // tick labels, configurable decimals, color or gradient, and safe clamping.
        function drawGauge(canvas, value, opts = {}) {
          // defaults
          const opt = {
            min: 0,
            max: 100,
            ticks: 6,
            color: '#00bfff',
            gradient: null,      // e.g. [{pos:0, color:'#0f0'}, {pos:0.5, color:'#ff0'}, {pos:1, color:'#f00'}]
            unit: '',
            labelPrefix: '',
            decimals: (Number.isInteger(opts && opts.decimals) ? opts.decimals : 0),
            startAngle: Math.PI, // semicircle: 180°
            endAngle: 0,         // 0°
            tickFont: '11px sans-serif',
            valueFont: 'bold 14px sans-serif',
            needleColor: '#222',
            bgArcColor: '#eee',
            ringWidth: 12,
            tickLength: 12,
            tickWidth: 1.5,
            ...opts
          };

          // device pixel ratio
          const dpr = window.devicePixelRatio || 1;
          const w = canvas.clientWidth;
          const h = canvas.clientHeight;
          canvas.width = Math.round(w * dpr);
          canvas.height = Math.round(h * dpr);
          const ctx = canvas.getContext('2d');
          ctx.setTransform(dpr, 0, 0, dpr, 0, 0); // scale once
          ctx.clearRect(0, 0, w, h);

          const cx = w / 2;
          const cy = h * 0.98; // center below to make semicircle
          const radius = Math.min(w * 0.42, h * 1.6);

          const startAngle = opt.startAngle;
          const endAngle = opt.endAngle;

          // clamp and compute ratio safely
          const min = Number(opt.min);
          const max = Number(opt.max);
          const safeRange = (max === min) ? 1 : (max - min);
          let rawValue = Number(value);
          if (!isFinite(rawValue)) rawValue = min;
          const ratio = Math.min(Math.max((rawValue - min) / safeRange, 0), 1);
          const angle = startAngle + (endAngle - startAngle) * ratio;

          // background arc
          ctx.lineWidth = opt.ringWidth;
          ctx.lineCap = 'round';
          ctx.strokeStyle = opt.bgArcColor;
          ctx.beginPath();
          ctx.arc(cx, cy, radius, startAngle, endAngle, false);
          ctx.stroke();

          // colored arc (support gradient or solid color)
          ctx.lineWidth = opt.ringWidth;
          ctx.lineCap = 'round';
          if (Array.isArray(opt.gradient) && opt.gradient.length > 0) {
            // create arc gradient along circumference (approximate using linear gradient across bounding box)
            const g = ctx.createLinearGradient(cx - radius, cy, cx + radius, cy);
            opt.gradient.forEach(item => g.addColorStop(Math.min(Math.max(item.pos, 0), 1), item.color));
            ctx.strokeStyle = g;
          } else {
            ctx.strokeStyle = opt.color;
          }
          ctx.beginPath();
          ctx.arc(cx, cy, radius, startAngle, angle, false);
          ctx.stroke();

          // ticks + tick labels
          const ticks = Math.max(1, Math.floor(opt.ticks));
          ctx.lineWidth = opt.tickWidth;
          ctx.strokeStyle = '#999';
          ctx.fillStyle = '#666';
          ctx.font = opt.tickFont;
          ctx.textAlign = 'center';
          ctx.textBaseline = 'middle';
          for (let i = 0; i <= ticks; i++) {
            const tRatio = i / ticks;
            const a = startAngle + (endAngle - startAngle) * tRatio;
            const inner = radius - opt.ringWidth/2 - opt.tickLength;
            const outer = radius - opt.ringWidth/2 + 3;
            const ix = cx + Math.cos(a) * inner;
            const iy = cy + Math.sin(a) * inner;
            const ox = cx + Math.cos(a) * outer;
            const oy = cy + Math.sin(a) * outer;
            ctx.beginPath();
            ctx.moveTo(ix, iy);
            ctx.lineTo(ox, oy);
            ctx.stroke();

            // numeric label near the inner tick
            const tickValue = min + (max - min) * tRatio;
            const label = (opt.decimals > 0) ? tickValue.toFixed(opt.decimals) : Math.round(tickValue).toString();
            const lx = cx + Math.cos(a) * (inner - 16);
            const ly = cy + Math.sin(a) * (inner - 16);
            ctx.fillText(label, lx, ly);
          }

          // needle
          ctx.save();
          ctx.translate(cx, cy);
          // rotation: make startAngle map to -PI so needle draws correctly; simpler to rotate to angle and draw upwards
          // ctx.rotate((-angle + Math.PI/2)); // rotate so that angle 0 = upward; adjusted by geometry
          ctx.rotate((value-min)*Math.PI/(max-min)-Math.PI/2);
          // draw needle as triangle
          ctx.fillStyle = opt.needleColor;
          ctx.beginPath();
          ctx.moveTo(-4, 10);
          ctx.lineTo(0, -radius + 10);
          ctx.lineTo(4, 10);
          ctx.closePath();
          ctx.fill();
          // pivot
          ctx.beginPath();
          ctx.fillStyle = '#444';
          ctx.arc(0, 10, 6, 0, 2 * Math.PI);
          ctx.fill();
          ctx.restore();

          // center label / value text
          ctx.fillStyle = '#222';
          ctx.font = opt.valueFont;
          ctx.textAlign = 'center';
          ctx.textBaseline = 'middle';
          const displayValue = (isFinite(rawValue)) ? rawValue.toFixed(opt.decimals) : '--';
          ctx.fillText(opt.labelPrefix + displayValue + (opt.unit || ''), cx, cy - radius * 0.35);

          // min/max on left/right (optional – keep but format)
          ctx.fillStyle = '#666';
          ctx.font = opt.tickFont;
          ctx.textAlign = 'left';
          ctx.fillText((opt.decimals > 0) ? min.toFixed(opt.decimals) : String(Math.round(min)), cx - radius + 8, cy + 6);
          ctx.textAlign = 'right';
          ctx.fillText((opt.decimals > 0) ? max.toFixed(opt.decimals) : String(Math.round(max)), cx + radius - 8, cy + 6);
        }


        // create gauge elements & options
        const gaugeTemp = document.getElementById('gauge_temp');
        const gaugeHumi = document.getElementById('gauge_humi');
        const gaugeLight = document.getElementById('gauge_light');

        const optsTemp = { min: -10, max: 60, unit: '°C', color: '#ff6b6b', ticks: 7 };
        const optsHumi = { min: 0, max: 100, unit: '%', color: '#4db6ac', ticks: 5 };
        const optsLight = { min: 0, max: 2000, unit: ' lx', color: '#ffd166', ticks: 8 };

        // initial draw with placeholders
        // drawGauge(gaugeTemp, 0, optsTemp);
        // drawGauge(gaugeHumi, 0, optsHumi);
        // drawGauge(gaugeLight, 0, optsLight);

        drawGauge(gaugeTemp, 23.4, {min:-10, max:60, ticks:7, color:'#ff6b6b', unit:' °C', decimals:1});
        drawGauge(gaugeHumi, 58,    {min:0,   max:100, ticks:5, color:'#4db6ac', unit:' %', decimals:0});
        drawGauge(gaugeLight, 320,  {min:0,   max:2000,ticks:8, color:'#ffd166', unit:' lx', decimals:0});

        // Helper: get temperature status
        // thresholds: cold <15, normal 15..30, hot >30  (
        function getTempStatus(st) {
          if (!isFinite(st)) return {label:'--', cls:'status-normal'};
          if (st == 0) return {label:'Cold', cls:'status-cold'};       // lạnh
          if (st == 1) return {label:'Normal', cls:'status-normal'}; // bình thường
          return {label:'Hot', cls:'status-hot'};                    // nóng
        }

        // Helper: get humidity status
        // thresholds: low <30, medium 30..60, high >60  (tweak if needed)
        function getHumStatus(st) {
          if (!isFinite(st)) return {label:'--', cls:'status-medium'};
          if (st == 0) return {label:'Low', cls:'status-low'};        // thấp
          if (st == 1) return {label:'Medium', cls:'status-medium'}; // trung bình
          return {label:'High', cls:'status-high'};                  // cao
        }

        // Helper: get AI status
        function getAIStatus(abnormal) {
          if (abnormal === true) {
            return {label:'Abnormal', cls:'status-hot'}; // bất thường
          } else if (abnormal === false) {
            return {label:'Normal', cls:'status-normal'}; // bình thường
          } else {
            return {label:'--', cls:'status-normal'};
          }
        }

        function updateGaugesFromData(d){
          // ensure numbers
          const t = (typeof d.temp === 'number') ? d.temp : Number(d.temp);
          const h = (typeof d.hum === 'number') ? d.hum : Number(d.hum);
          const l = (typeof d.light === 'number') ? d.light : Number(d.light);
          const tst = (typeof d.blink_stat === 'number') ? d.blink_stat : Number(d.blink_stat);
          const hst = (typeof d.neo_stat === 'number') ? d.neo_stat : Number(d.neo_stat);
          const abn = d.abnormal;

          console.log(d);

          // update text fields
          document.getElementById('temp').innerText = isFinite(t) ? t.toFixed(1) : '--';
          document.getElementById('hum').innerText = isFinite(h) ? h.toFixed(1) : '--';
          document.getElementById('light').innerText = isFinite(l) ? l.toFixed(0) : '--';

          // redraw gauges
          // drawGauge(gaugeTemp, isFinite(t) ? t : optsTemp.min, optsTemp);
          // drawGauge(gaugeHumi, isFinite(h) ? h : optsHumi.min, optsHumi);
          // drawGauge(gaugeLight, isFinite(l) ? l : optsLight.min, optsLight);

          drawGauge(gaugeTemp, isFinite(t) ? t : -10, {min:-10, max:60, ticks:7, color:'#ff6b6b', unit:' °C', decimals:1});
          drawGauge(gaugeHumi, isFinite(h) ? h : 0, {min:0,   max:100, ticks:5, color:'#4db6ac', unit:' %', decimals:1});
          drawGauge(gaugeLight, isFinite(l) ? l : 0, {min:0,   max:2000,ticks:8, color:'#ffd166', unit:' lx', decimals:0});


          // compute and show statuses
          const tstat = getTempStatus(tst);
          const hstat = getHumStatus(hst);
          const aistat = getAIStatus(abn);

          const tempBadge = document.getElementById('temp_status');
          tempBadge.innerText = tstat.label;
          // set class
          tempBadge.className = 'status-badge ' + tstat.cls;

          const humBadge = document.getElementById('hum_status');
          humBadge.innerText = hstat.label;
          humBadge.className = 'status-badge ' + hstat.cls;

          const aiBadge = document.getElementById('ai_status');
          aiBadge.innerText = aistat.label;
          aiBadge.className = 'status-badge ' + aistat.cls;

          let advice = "";
          if (abn) {
            advice = "AI: Phát hiện điều kiện bất thường — kiểm tra cảm biến hoặc thông gió/điều hòa.";
          } else if (abn === false) {
            advice = "AI: Điều kiện trong giới hạn bình thường.";
          } else {
            advice = "AI: Chưa rõ trạng thái.";
          }
          document.getElementById('ai_text').innerText = advice + "\n";
        }

        // Toggle LED function (keeps original behaviour)
        function toggleLED(id) {
          fetch('/toggle?led='+id)
            .then(response=>response.json())
            .then(json=>{
              if (json.led1 !== undefined) document.getElementById('l1').innerText=json.led1;
              if (json.led2 !== undefined) document.getElementById('l2').innerText=json.led2;
            })
            .catch(err => console.warn('LED toggle failed', err));
        }

        // Polling sensors every 3s (keeps original endpoint)
        async function pollSensors(){
          try {
            const res = await fetch('/sensors', {cache:'no-store'});
            if (!res.ok) throw new Error('Network');
            const d = await res.json();
            // expected shape: {temp:..., hum:..., light:..., blink_stat:..., neo_stat:..., abnormal:...}
            updateGaugesFromData(d);
          } catch (e) {
            console.warn('Poll failed', e);
          }
        }

        // start polling
        pollSensors();
        setInterval(pollSensors, 3000);

        // make canvases responsive to resize
        let resizeTimer;
        window.addEventListener('resize', ()=>{
          clearTimeout(resizeTimer);
          resizeTimer = setTimeout(()=> {
            // redraw using current displayed values
            updateGaugesFromData({
              temp: Number(document.getElementById('temp').innerText) || optsTemp.min,
              hum:  Number(document.getElementById('hum').innerText) || optsHumi.min,
              light: Number(document.getElementById('light').innerText) || optsLight.min
            });
          }, 120);
        });
      </script>
    </body>
    </html>
  )rawliteral";
  
}


// return R"rawliteral(
//   <!DOCTYPE html>
//   <html lang="vi">
//   <head>
//     <meta charset="UTF-8">
//     <meta name="viewport" content="width=device-width, initial-scale=1.0">
//     <title>ESP32 Dashboard</title>
//     <style>
//       body {
//         font-family: "Segoe UI", Arial, sans-serif;
//         background: #f2f3f5;
//         color: #333;
//         text-align: center;
//         margin: 0;
//         height: 100vh;
//         display: flex;
//         flex-direction: column;
//         align-items: center;
//         justify-content: center;
//       }

//       .logo {
//         width: 220px;
//         height: 90px;
//         border-radius: 20px;
//         box-shadow: 0 4px 10px rgba(0,0,0,0.2);
//         margin-bottom: 25px;
//         background: #f2f3f5;
//         object-fit: contain;
//         padding: 10px 15px;
//       }

//       .container {
//         background: linear-gradient(135deg, #1e90ff, #00bfff);
//         padding: 35px 45px;
//         border-radius: 20px;
//         box-shadow: 0 4px 25px rgba(0,0,0,0.15);
//         width: 90%;
//         max-width: 400px;
//         color: #fff;
//         backdrop-filter: blur(6px);
//       }

//       h1 {
//         font-size: 1.8em;
//         margin-bottom: 20px;
//       }

//       .sensor {
//         font-size: 1.1em;
//         margin: 10px 0;
//       }

//       .sensor span {
//         font-weight: bold;
//         color: #00ffcc;
//       }

//       button {
//         margin: 10px;
//         background: #00ffcc;
//         color: #000;
//         font-weight: bold;
//         border: none;
//         border-radius: 20px;
//         padding: 10px 20px;
//         cursor: pointer;
//         transition: all 0.3s;
//         font-size: 1em;
//       }

//       button:hover {
//         background: #00e0b0;
//         transform: scale(1.05);
//       }

//       #settings {
//         background: #f2f3f5;
//         color: #007bff;
//         font-weight: bold;
//       }

//       #settings:hover {
//         background: #e6f3ff;
//       }

//       .gauges-container {
//         display        : flex;
//         flex-wrap      : wrap;
//         gap            : 30px;
//         justify-content: center;
//       }

//       .gauge-card {
//         background   : white;
//         border-radius: 16px;
//         box-shadow   : 0 6px 16px rgba(0, 0, 0, 0.1);
//         padding      : 30px;
//         text-align   : center;
//         width        : 300px;
//         transition   : transform 0.3s ease;
//       }

//       #gauge_temp,
//       #gauge_humi {
//         width : 260px;
//         height: 260px;
//         margin: 0 auto;
//       }

//     </style>
//   </head>

//   <body>
//     <div class="container">
//       <h1>📊 ESP32 Dashboard</h1>

      
//       <div class="sensor">
//         🌡️ Nhiệt độ: <span id="temp">)rawliteral" +
//          String(temperature) + R"rawliteral(</span> &deg;C
//       </div>
//       <div class="sensor">
//         💧 Độ ẩm: <span id="hum">)rawliteral" +
//          String(humidity) + R"rawliteral(</span> %
//       </div>
//       <div class="sensor">
//         🌿 Ánh sáng: <span id="light">)rawliteral" +
//          String(light) + R"rawliteral(</span> lx
//       </div>
//     </div>

//       <div>
//         <button onclick='toggleLED(1)'>💡 LED1: <span id="l1">)rawliteral" +
//          led1 + R"rawliteral(</span></button>
//         <button onclick='toggleLED(2)'>💡 LED2: <span id="l2">)rawliteral" +
//          led2 + R"rawliteral(</span></button>
//       </div>

//       <div>
//         <button id="wifi settings" onclick="window.location='/settings'">⚙️ Cài đặt Wifi</button>
//         <!-- <button id="AP settings" onclick="window.location='/apsettings'">📡 Cài đặt AP</button> -->
//       </div>
//     </div>

//     <script>
//       function toggleLED(id) {
//         fetch('/toggle?led='+id)
//           .then(response=>response.json())
//           .then(json=>{
//             document.getElementById('l1').innerText=json.led1;
//             document.getElementById('l2').innerText=json.led2;
//           });
//       }


      
//       setInterval(()=>{
//         fetch('/sensors')
//           .then(res=>res.json())
//           .then(d=>{
//             document.getElementById('temp').innerText=d.temp;
//             document.getElementById('hum').innerText=d.hum;
//             document.getElementById('light').innerText=d.light;
//           });
//       },3000);
//     </script>
//   </body>
//   </html>
//   )rawliteral";


//  <div class="sensor">
//         🌡️ Nhiệt độ: <span id="temp">)rawliteral" +
//          String(temperature) + R"rawliteral(</span> &deg;C
//       </div>
//       <div class="sensor">
//         💧 Độ ẩm: <span id="hum">)rawliteral" +
//          String(humidity) + R"rawliteral(</span> %
//       </div>
//       <div class="sensor">
//         🌿 Ánh sáng: <span id="light">)rawliteral" +
//          String(light) + R"rawliteral(</span> lx
//       </div>


// setInterval(()=>{
//         fetch('/sensors')
//           .then(res=>res.json())
//           .then(d=>{
//             document.getElementById('temp').innerText=d.temp;
//             document.getElementById('hum').innerText=d.hum;
//             document.getElementById('light').innerText=d.light;
//           });
//       },3000);

String settingsPage()
{
  return R"rawliteral(
   <!DOCTYPE html>
  <html lang="vi">
  <head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Wi-Fi Settings</title>
    <style>
      body {
        font-family: "Segoe UI", Arial, sans-serif;
        background: #f2f3f5;
        color: #333;
        text-align: center;
        margin: 0;
        height: 100vh;
        display: flex;
        flex-direction: column;
        align-items: center;
        justify-content: center;
      }

      .logo {
        width: 220px;
        height: 90px;
        border-radius: 20px;
        box-shadow: 0 4px 10px rgba(0,0,0,0.2);
        margin-bottom: 25px;
        background: #f2f3f5;
        object-fit: contain;
        padding: 10px 15px;
      }

      .container {
        background: linear-gradient(135deg, #1e90ff, #00bfff);
        padding: 35px 45px;
        border-radius: 20px;
        box-shadow: 0 4px 25px rgba(0,0,0,0.15);
        width: 90%;
        max-width: 400px;
        color: #f2f3f5;
        backdrop-filter: blur(6px);
      }

      h1 {
        font-size: 1.8em;
        margin-bottom: 20px;
      }

      input[type=text], input[type=password] {
        width: 100%;
        padding: 10px;
        border: none;
        border-radius: 10px;
        font-size: 1em;
        box-sizing: border-box;
        margin-bottom: 15px;
        outline: none;
      }

      button {
        margin-top: 10px;
        background: #00ffcc;
        color: #000;
        font-weight: bold;
        border: none;
        border-radius: 25px;
        padding: 10px 20px;
        cursor: pointer;
        transition: all 0.3s;
        font-size: 1em;
      }

      button:hover {
        background: #00e0b0;
        transform: scale(1.05);
      }

      #back {
        background: #f2f3f5;
        color: #007bff;
        margin-left: 5px;
      }

      #back:hover {
        background: #e6f3ff;
      }

      #msg {
        margin-top: 10px;
        font-weight: 500;
      }
    </style>
  </head>

  <body>
    <img src="mobius.png" class="logo" alt="Project Logo">
    <div class="container">
      <h1>⚙️ Cấu hình</h1>
      <form id="wifiForm">
        <input name="ssid" id="ssid" type="text" placeholder="Tên Wi-Fi (SSID)" required><br>
        <input name="password" id="pass" type="password" placeholder="Mật khẩu (bỏ trống nếu không có)"><br>
        <input name="token" id="token" type="text" placeholder="Token để truy cập vào Core IoT" required><br>
        <input name="server" id="server" type="text" placeholder="Địa chỉ Core IoT (ví dụ: app.coreiot.io)" required><br>
        <input name="port" id="port" type="number" placeholder="Cổng kết nối (default là 1883)" required><br><br>
        <button type="submit">Kết nối</button>
        <button type="button" id="back" onclick="window.location='/'">Quay lại</button>
      </form>
      <div id="msg"></div>
    </div>

    <script>
      document.getElementById('wifiForm').onsubmit = function(e){
        e.preventDefault();
        let ssid = document.getElementById('ssid').value;
        let pass = document.getElementById('pass').value;
        let token = document.getElementById('token').value;
        let server = document.getElementById('server').value;
        let port = document.getElementById('port').value;
        fetch('/connect?ssid='+encodeURIComponent(ssid)+'&pass='+encodeURIComponent(pass)+'&token='+encodeURIComponent(token)+'&server='+encodeURIComponent(server)+'&port='+encodeURIComponent(port))
          .then(r=>r.text())
          .then(msg=>{
            document.getElementById('msg').innerText = msg;
          });
      };
    </script>
  </body>
  </html>
  )rawliteral";
}


String APsettingsPage()
{
  return R"rawliteral(
   <!DOCTYPE html>
  <html lang="vi">
  <head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Wi-Fi Settings</title>
    <style>
      body {
        font-family: "Segoe UI", Arial, sans-serif;
        background: #f2f3f5;
        color: #333;
        text-align: center;
        margin: 0;
        height: 100vh;
        display: flex;
        flex-direction: column;
        align-items: center;
        justify-content: center;
      }

      .logo {
        width: 220px;
        height: 90px;
        border-radius: 20px;
        box-shadow: 0 4px 10px rgba(0,0,0,0.2);
        margin-bottom: 25px;
        background: #f2f3f5;
        object-fit: contain;
        padding: 10px 15px;
      }

      .container {
        background: linear-gradient(135deg, #1e90ff, #00bfff);
        padding: 35px 45px;
        border-radius: 20px;
        box-shadow: 0 4px 25px rgba(0,0,0,0.15);
        width: 90%;
        max-width: 400px;
        color: #f2f3f5;
        backdrop-filter: blur(6px);
      }

      h1 {
        font-size: 1.8em;
        margin-bottom: 20px;
      }

      input[type=text], input[type=password] {
        width: 100%;
        padding: 10px;
        border: none;
        border-radius: 10px;
        font-size: 1em;
        box-sizing: border-box;
        margin-bottom: 15px;
        outline: none;
      }

      button {
        margin-top: 10px;
        background: #00ffcc;
        color: #000;
        font-weight: bold;
        border: none;
        border-radius: 25px;
        padding: 10px 20px;
        cursor: pointer;
        transition: all 0.3s;
        font-size: 1em;
      }

      button:hover {
        background: #00e0b0;
        transform: scale(1.05);
      }

      #back {
        background: #f2f3f5;
        color: #007bff;
        margin-left: 5px;
      }

      #back:hover {
        background: #e6f3ff;
      }

      #msg {
        margin-top: 10px;
        font-weight: 500;
      }
    </style>
  </head>

  <body>
    <div class="container">
      <h1>⚙️ Cấu hình</h1>
      <form id="wifiForm">
        <input name="ssid" id="AP_ssid" type="text" placeholder="Tên điểm  truy cập (SSID)" required><br>
        <input name="password" id="AP_pass" type="password" placeholder="Mật khẩu (bỏ trống nếu không có)"><br><br>
        <button type="submit">Lưu</button>
        <button type="button" id="back" onclick="window.location='/'">Quay lại</button>
      </form>
      <div id="APmsg"></div>
    </div>

    <script>
      document.getElementById('APForm').onsubmit = function(e){
        e.preventDefault();
        let ap_ssid = document.getElementById('AP_ssid').value;
        let ap_pass = document.getElementById('AP_pass').value;
        fetch('/setAP?AP_ssid='+encodeURIComponent(ssid)+'&AP_pass='+encodeURIComponent(pass))
          .then(r=>r.text())
          .then(msg=>{
            document.getElementById('APmsg').innerText = msg;
          });
      };
    </script>
  </body>
  </html>
  )rawliteral";
}
// ============ Secrets =============
void write_userSecrets(const char *ssid, const char *password, const char *coreiot_token = "", const char *coreiot_server = "", int coreiot_port = 1883)
{
  if (!LittleFS.begin(true))
  {
    Serial.println("An error has occurred while mounting LittleFS");
    return;
  }
  File f = LittleFS.open("/userSecrets.json", "w");
  if (!f)
  {
    Serial.println("Failed to open secrets file for writing");
    return;
  }
  StaticJsonDocument<256> doc;
  doc["ssid"] = ssid;
  doc["password"] = password;
  doc["token"] = coreiot_token;
  doc["server"] = coreiot_server;
  doc["port"] = coreiot_port;
  serializeJson(doc, f);
  f.close();
  Serial.println("Secrets saved");
  Serial.print("SSID: ");
  Serial.println(ssid);
  Serial.print("Password: ");
  Serial.println(password);
  Serial.print("CoreIoT Token: ");
  Serial.println(coreiot_token);
  Serial.print("CoreIoT Server: ");
  Serial.println(coreiot_server);
  Serial.print("CoreIoT Port: ");
  Serial.println(coreiot_port);
}

void read_userSecrets()
{
  if (!LittleFS.begin(true))
  {
    Serial.println("An error has occurred while mounting LittleFS");
    return;
  }
  File f = LittleFS.open("/userSecrets.json", "r");
  if (!f)
  {
    Serial.println("Failed to open secrets file for reading");
    return;
  }
  size_t size = f.size();
  if (size > 1024)
  {
    Serial.println("Secrets file size is too large");
    return;
  }
  std::unique_ptr<char[]> buf(new char[size]);
  f.readBytes(buf.get(), size);
  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, buf.get());
  if (error)
  {
    Serial.println(error.c_str());
    Serial.println("Failed to parse secrets file");
    return;
  }
  wifi_ssid = doc["ssid"].as<String>();
  wifi_password = doc["password"].as<String>();
  coreiot_token = doc["token"].as<String>();
  coreiot_server = doc["server"].as<String>();
  coreiot_port = doc["port"].as<int>();
  Serial.println("Secrets loaded");
}


void write_serverSecrets(const char *ap_ssid, const char *ap_password)
{
  if (!LittleFS.begin(true))
  {
    Serial.println("An error has occurred while mounting LittleFS");
    return;
  }
  File f = LittleFS.open("/serverSecrets.json", "w");
  if (!f)
  {
    Serial.println("Failed to open server secrets file for writing");
    return;
  }
  StaticJsonDocument<256> doc;
  doc["ap_ssid"] = ap_ssid;
  doc["ap_password"] = ap_password;
  serializeJson(doc, f);
  f.close();
  Serial.println("Server secrets saved");
  Serial.print("AP SSID: ");
  Serial.println(ap_ssid);
  Serial.print("AP Password: ");
  Serial.println(ap_password);
}

void read_serverSecrets()
{
  if (!LittleFS.begin(true))
  {
    Serial.println("An error has occurred while mounting LittleFS");
    return;
  }
  File f = LittleFS.open("/serverSecrets.json", "r");
  if (!f)
  {
    Serial.println("Failed to open server secrets file for reading");
    return;
  }
  size_t size = f.size();
  if (size > 1024)
  {
    Serial.println("Server secrets file size is too large");
    return;
  }
  std::unique_ptr<char[]> buf(new char[size]);
  f.readBytes(buf.get(), size);
  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, buf.get());
  if (error)
  {
    Serial.println(error.c_str());
    Serial.println("Failed to parse server secrets file");
    return;
  }
  ssid = doc["ap_ssid"].as<String>();
  password = doc["ap_password"].as<String>();
  Serial.println("Server secrets loaded");
}

bool check_secrets(String filePath = "/userSecrets.json")
{
  if (!LittleFS.exists(filePath))
  {
    Serial.println("Secrets file " + filePath + " does not exist");
    return false;
  }
  if (!LittleFS.begin(true))
  {
    Serial.println("An error has occurred while mounting LittleFS");
    return false;
  }
  return true;
}

// ========== Handlers ==========
void handleRoot() { server.send(200, "text/html", mainPage()); }


void handleToggle()
{
  lightState currentLightState;
  if (xQueueReceive(lightStateCmd, &currentLightState, 0) == pdPASS) {
    // Successfully received data from the queue
    // glob_sensorData = copy;
    // xQueueSend(lightStateCmd, &currentLightState, 0);
  }

  int led = server.arg("led").toInt();
  if (led == 1)
  {
    // led1_state = !led1_state;
    // currentLightState.neoState = !currentLightState.neoState;
    led1_state = !currentLightState.blinkState;
    Serial.println("YOUR CODE TO CONTROL LED1");
    // blink_state = led1_state; // Example: sync blink state with LED1
    currentLightState.blinkState = led1_state;
  }
  else if (led == 2)
  {
    // led2_state = !led2_state;
    led2_state = !currentLightState.neoState;
    // currentLightState.neoState = !currentLightState.neoState;
    Serial.println("YOUR CODE TO CONTROL LED2");
    // neo_state = led2_state; // Example: sync NeoPixel state with LED2
    currentLightState.neoState = led2_state;
  }
  xQueueSend(lightStateCmd, &currentLightState, 0);
  server.send(200, "application/json",
              // "{\"led1\":\"" + String(led1_state ? "ON" : "OFF") +
              //     "\",\"led2\":\"" + String(led2_state ? "ON" : "OFF") + "\"}");
              "{\"led1\":\"" + String(currentLightState.blinkState ? "ON" : "OFF") +
                  "\",\"led2\":\"" + String(currentLightState.neoState ? "ON" : "OFF") + "\"}");
}

void handleSensors()
{
  // float t = glob_temperature;
  // float h = glob_humidity;
  sensorData copy;
  // int mode;
  lightMode mode;
  bool result;
  if (xQueueReceive(pressQueue, &copy, portMAX_DELAY) == pdPASS)
  {
    // sensorData now has the latest data
    // copy = glob_sensorData;
    // glob_sensorData = copy;
    // Serial.println("Sensor Data received in server:");
    xQueueSend(pressQueue, &copy, 0);
  }
  if (xQueueReceive(lightModeCmd, &mode, portMAX_DELAY) == pdPASS)
  {
    // sensorData now has the latest data
    // copy = glob_sensorData;
    // glob_sensorData = copy;
    // Serial.println("Light Data received in server:");
    xQueueSend(lightModeCmd, &mode, 0);
  }
  if (xQueueReceive(AI_Abnormal_Detect, &result, portMAX_DELAY) == pdPASS)
  {
    xQueueSend(AI_Abnormal_Detect, &result, 0);
  }

  // String json = "{\"temp\":" + String(t) + ",\"hum\":" + String(h) + "}";
  String json = "{\"temp\":" + String(copy.temperature) + 
  ",\"hum\":" + String(copy.humidity) +
  ",\"light\":" + String(copy.light) +
  // ",\"stat\":" + String(mode) +
  ",\"blink_stat\":" + String(mode.blinkMode) +
  ",\"neo_stat\":" + String(mode.humidLevel) +
  ",\"abnormal\":" + String(result ? "true" : "false") +
  "}";
  Serial.println("Payload: " + json);
  server.send(200, "application/json", json);
}

void handleSettings() { server.send(200, "text/html", settingsPage()); }
void handleConnect()
{
  wifi_ssid = server.arg("ssid");
  wifi_password = server.arg("pass");
  coreiot_token = server.arg("token");
  coreiot_server = server.arg("server");
  coreiot_port = server.arg("port").toInt();

  write_userSecrets(wifi_ssid.c_str(), wifi_password.c_str(), coreiot_token.c_str(), coreiot_server.c_str(), coreiot_port);

  server.send(200, "text/plain", "Connecting....");
  connecting = true;
  connect_start_ms = millis();
  connectToWiFi();

}

void handleAPSettings() { server.send(200, "text/html", APsettingsPage()); }
void handleCredentialChange(String newSSID, String newPassword) {
  // Validate inputs
  if (newSSID.length() < 1 || newSSID.length() > 32) {
    Serial.println("Invalid SSID length");
    return;
  }
  
  if (newPassword.length() < 8 || newPassword.length() > 63) {
    Serial.println("Password must be 8-63 characters");
    return;
  }
  
  restartAPWithNewCredentials(newSSID, newPassword);
}

void restartAPWithNewCredentials(String newSSID, String newPassword) {
  // Save new credentials
  // saveAPCredentials(newSSID, newPassword);
  write_serverSecrets(newSSID.c_str(), newPassword.c_str());
  
  // Update global variables
  ssid = newSSID;
  password = newPassword;
  
  // Stop current AP
  WiFi.softAPdisconnect(true);
  delay(100);
  
  // Start AP with new credentials
  WiFi.softAP(ssid.c_str(), password.c_str());
  
  Serial.println("AP restarted with new credentials:");
  Serial.println("SSID: " + ssid);
  // Serial.println("IP: " + WiFi.softAPIP().toString());
}
void handleSetAP()
{
  ssid = server.arg("AP_ssid");
  password = server.arg("AP_pass");

  handleCredentialChange(ssid, password);
  isAPMode = false;
  Serial.println("Reseting the server...");
  // write_serverSecrets(ssid.c_str(), password.c_str());

  // restartAPWithNewCredentials(ssid, password);

  server.send(200, "text/plain", "AP Settings Saved.");

  // restart the whole server
  // WiFi.mode(WIFI_AP_STA); // Re-enable both AP and STA modes
  // connecting = true;
  // startAP();
  // setupServer();
}
// ========== WiFi ==========
void setupServer()
{
  server.on("/", HTTP_GET, handleRoot);
  server.on("/toggle", HTTP_GET, handleToggle);
  server.on("/sensors", HTTP_GET, handleSensors);
  server.on("/settings", HTTP_GET, handleSettings);
  server.on("/connect", HTTP_GET, handleConnect);
  // server.on("/APsettings", HTTP_GET, handleAPSettings);
  // server.on("/setAP", HTTP_GET, handleSetAP);
  server.serveStatic("/mobius.png", LittleFS, "/mobius.png");
  server.begin();
}

void startAP()
{
  // WiFi.mode(WIFI_AP);
  if (check_secrets("/serverSecrets.json"))
  {
    read_serverSecrets();
  }
  WiFi.softAP(ssid.c_str(), password.c_str());
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());
  isAPMode = true;
  connecting = false;
}

void connectToWiFi()
{
  // WiFi.mode(WIFI_STA);
  if (wifi_password.isEmpty())
  {
    WiFi.begin(wifi_ssid.c_str());
  }
  else
  {
    WiFi.begin(wifi_ssid.c_str(), wifi_password.c_str());
  }
  Serial.print("Connecting to: ");
  Serial.print(wifi_ssid.c_str());

  Serial.print(" Password: ");
  Serial.print(wifi_password.c_str());
}
// ========== Main task ==========
void main_server_task(void *pvParameters)
{
  pinMode(BOOT_PIN, INPUT_PULLUP);

  Serial.println("server section");
  WiFi.mode(WIFI_AP_STA); // Enable both AP and STA modes

  if (check_secrets("/serverSecrets.json")==false) {
    Serial.println("No server secrets found, using default AP credentials.");
    ssid = "Luma-ESP32";
    password = "12345678";
    write_serverSecrets(ssid.c_str(), password.c_str());
    Serial.println("Default server secrets saved.");
  }

  startAP();
  setupServer();

  if (check_secrets()) {
    read_userSecrets();
    connecting = true;
    connect_start_ms = millis();
    connectToWiFi();
  } else {
    connecting = false;
  }

  while (1)
  {
    server.handleClient();

    // BOOT Button to switch to AP Modeq
    if (digitalRead(BOOT_PIN) == LOW)
    {
      vTaskDelay(100);
      if (digitalRead(BOOT_PIN) == LOW)
      {
        if (!isAPMode)
        {
          startAP();
          setupServer();
        }
      }
    }
    if (!isAPMode)
    {
      startAP();
      setupServer();
    }

    // STA Mode
    if (connecting)
    {
      if (WiFi.status() == WL_CONNECTED)
      {
        // handleRoot();
        // write_secrets(wifi_ssid.c_str(), wifi_password.c_str(), coreiot_token.c_str(), coreiot_server.c_str(), coreiot_port);
        Serial.print("STA IP address: ");
        Serial.println(WiFi.localIP());
        // isWifiConnected = true; // Internet access

        // isAPMode = false;
        connecting = false;
        
        Serial.println("end main server task, to next task");

        xSemaphoreGive(xBinarySemaphoreInternet);
        // vTaskDelete(NULL);
        // break;
      }
      else if (millis() - connect_start_ms > 10000)
      { // timeout 10s
        Serial.println("WiFi connect failed! Back to AP.");
        startAP();
        setupServer();
        connecting = false;
        // isWifiConnected = false;
      }
    }

    vTaskDelay(20); // avoid watchdog reset
  }
}