#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

#include "web.h"

ESP8266WebServer server(80);

extern float liveDistance;
extern float liveWaterHeight;
extern float liveWaterPercent;

void webBegin()
{
    server.on("/", []()
    {
        String html = "";

        html += R"rawliteral(
<!DOCTYPE html>
<html>
<head>

<meta charset="UTF-8">

<meta name="viewport"
content="width=device-width, initial-scale=1.0">

<meta http-equiv="refresh"
content="2">

<title>Smart Water Tank</title>

<style>

*{
margin:0;
padding:0;
box-sizing:border-box;
font-family:Arial,Helvetica,sans-serif;
}

body{
background:#08111f;
color:white;
overflow-x:hidden;
}

.header{
height:70px;
background:#0d1728;
display:flex;
align-items:center;
justify-content:space-between;
padding:0 20px;
border-bottom:1px solid #1f3657;
}

.logo{
display:flex;
align-items:center;
gap:15px;
font-size:34px;
font-weight:bold;
color:#35b8ff;
}

.menu{
font-size:30px;
cursor:pointer;
}

.refresh{
font-size:30px;
cursor:pointer;
}

.container{
padding:20px;
max-width:1200px;
margin:auto;
}

.card{
background:#101d33;
border-radius:20px;
padding:20px;
margin-bottom:20px;
box-shadow:0 0 25px rgba(0,180,255,.15);
}

.title{
font-size:28px;
text-align:center;
color:#3bbdff;
margin-bottom:20px;
font-weight:bold;
}

</style>

</head>

<body>

<div class="header">

<div class="menu">
☰
</div>

<div class="logo">
💧 Smart Water Tank
</div>

<div class="refresh">
⟳
</div>

</div>

<div class="container">

<div class="card">

<div class="title">
WATER LEVEL
</div>

)rawliteral";


html += R"rawliteral(

<div style="display:flex;justify-content:center;">

<div style="
width:220px;
height:320px;
border:6px solid #4fc3f7;
border-radius:35px;
position:relative;
overflow:hidden;
background:#0b1725;
box-shadow:0 0 30px rgba(0,180,255,.5);
">

<div style="
position:absolute;
bottom:0;
left:0;
width:100%;
height:)rawliteral";

        html += String(liveWaterPercent, 1);

        html += R"rawliteral(%;
background:linear-gradient(#00c6ff,#0066ff);
transition:height 1s;
"></div>

<div style="
position:absolute;
top:45%;
left:50%;
transform:translate(-50%,-50%);
font-size:36px;
font-weight:bold;
color:white;
text-shadow:2px 2px 6px black;
">)rawliteral";

        html += String(liveWaterPercent, 1);

        html += R"rawliteral(%</div>

</div>

</div>

<br>

<div class="card">

<div style="font-size:22px;">
📏 Distance :
)rawliteral";

        html += String(liveDistance,1);

        html += R"rawliteral( cm
</div>

<br>

<div style="font-size:22px;">
💧 Water Height :
)rawliteral";

        html += String(liveWaterHeight,1);

        html += R"rawliteral( cm
</div>

<br>

<div style="font-size:22px;">
📊 Water Level :
)rawliteral";

        html += String(liveWaterPercent,1);

        html += R"rawliteral( %
</div>

)rawliteral";

html += R"rawliteral(

<div style="font-size:22px;margin-top:15px;">
⚙️ Motor :
)rawliteral";

        if (liveWaterPercent <= 25.0)
        {
            html += "<span style='color:#00ff00;font-weight:bold;'>🟢 ON</span>";
        }
        else
        {
            html += "<span style='color:#ff4444;font-weight:bold;'>🔴 OFF</span>";
        }

        html += R"rawliteral(
</div>

<br>

<div style="font-size:18px;color:#7dd3fc;">
📶 ESP8266 Connected
</div>

</div>

<div style="
text-align:center;
padding:20px;
color:#94a3b8;
font-size:16px;
">
Smart Water Tank Dashboard v3.0
</div>

</div>

</body>
</html>

)rawliteral";

        server.send(200, "text/html", html);
    });

    server.begin();
    Serial.println("Web Server Started");
}

void webHandle()
{
    server.handleClient();
}