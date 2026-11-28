// SPDX-License-Identifier: GPL-2.0-only
/*
	FrameSlots.h -- which of the engine's three frame slots belongs to whom.

	The engine thread draws into one slot, the render thread copies out of
	another, and the third sits between them holding either the newest frame or
	a slot nobody needs. The engine never waits for the render thread and the
	render thread never waits for the engine: a stall on Resolume's render
	thread is a dropped show.

	## What it is shaped by

	**Each slot has exactly one owner at every instant, and ownership changes
	hands only in an atomic exchange.** The engine owns `back`, the render
	thread owns `front`, and `middle` is the one shared word. Publishing swaps
	the engine's finished slot into the middle and takes whatever was there;
	taking swaps the render thread's old slot into the middle and takes the
	newest frame. Neither side ever names a slot the other might hold, so a
	frame is never written while it is copied, whatever order the two threads
	run in. A FRESH bit in the middle word says it holds a frame the render
	thread has not taken yet.

	**This replaced a handoff that degraded to ONE shared buffer.** It kept a
	`ready` slot and a `spare` the consumer handed back only after its copy, and
	initialised that spare to slot 1, so slot 2 was never used. A publish that
	landed during a copy took the stale spare, which was the slot it had just
	published; from then on the engine drew into the very slot the render
	thread copied, and a draw that overlapped a copy was a torn frame. That
	takes the engine drawing while a copy is under way, so it was rare at 1x
	on a 60 fps composition and grew with Speed, and with a composition
	running slower than Doom's 35 Hz. `resotest --check-slots` drives the
	handoff through those orders one step at a time; the old one failed all
	four checks.

	The render thread keeps `front` between calls: the slot it last took is
	still its own until its next take, which is what lets it copy without
	holding anything.
*/
#ifndef RESODOOM_FRAME_SLOTS_H
#define RESODOOM_FRAME_SLOTS_H

#include <stdatomic.h>

#define RD_SLOT_FRESH 4 /* above the slot indices 0..2 */

typedef struct rd_slots
{
	atomic_int middle; /* a slot index, | RD_SLOT_FRESH when it is a new frame */
	int        back;   /* the engine's: being drawn into                       */
	int        front;  /* the render thread's: last taken                      */
} rd_slots;

/* Both threads idle: before the engine starts. */
static inline void rd_slots_reset( rd_slots* s )
{
	s->back  = 0;
	s->front = 2;
	atomic_store( &s->middle, 1 );
}

/* Engine: the slot to draw into. */
static inline int rd_slots_writing( const rd_slots* s ) { return s->back; }

/* Engine: the slot just drawn is complete. Hands it over and takes the free
   one -- the render thread's old slot, or an unread frame now superseded. */
static inline int rd_slots_publish( rd_slots* s )
{
	const int previous = atomic_exchange( &s->middle, s->back | RD_SLOT_FRESH );
	s->back            = previous & ~RD_SLOT_FRESH;
	return s->back;
}

/* Render thread: the newest frame's slot, now its own to read until the next
   take; or -1 if nothing new has been published since the last one. Only the
   engine sets FRESH and only this clears it, so a FRESH load stays FRESH. */
static inline int rd_slots_take( rd_slots* s )
{
	if( !( atomic_load( &s->middle ) & RD_SLOT_FRESH ) )
		return -1;
	const int previous = atomic_exchange( &s->middle, s->front );
	s->front           = previous & ~RD_SLOT_FRESH;
	return s->front;
}

/* Render thread: finished with the slot take returned. Nothing to hand back:
   the slot stays its own until the next take swaps it into the middle. */
static inline void rd_slots_done( rd_slots* s, int slot )
{
	(void)s;
	(void)slot;
}

/* For the checks: the published frame waiting to be taken, or -1. */
static inline int rd_slots_waiting( rd_slots* s )
{
	const int middle = atomic_load( &s->middle );
	return ( middle & RD_SLOT_FRESH ) ? ( middle & ~RD_SLOT_FRESH ) : -1;
}

#endif /* RESODOOM_FRAME_SLOTS_H */
