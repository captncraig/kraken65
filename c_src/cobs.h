#ifndef COBS_H
#define COBS_H

void start_packet(unsigned char id);
void add_packet_data(unsigned char byte);
void end_packet(void);

void packet_received(void);

#endif