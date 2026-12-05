
#pragma once
#ifndef WEBSERVER_H
#define WEBSERVER_H

// Starts the TrafficMind web interface (blocks until the program is closed).
// Open http://localhost:8080 in a browser. Needs web/index.html next to the project.
void runWebServer(int port = 8080);

#endif