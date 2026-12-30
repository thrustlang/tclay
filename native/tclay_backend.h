/*
 * MIT License
 *
 * Copyright (c) 2026 Stevens Benavides
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#ifndef TCLAY_BACKEND_H
#define TCLAY_BACKEND_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Backend contract implemented by an application project.
 *
 * `commands` points to a Clay_RenderCommandArray from clay.h. A backend may
 * include "vendor/clay/clay.h" (from tclay/native) to read the render commands,
 * or expose smaller draw functions for Thrust to call per command.
 *
 * The tclay native library provides weak no-op fallbacks for these symbols.
 * Strong definitions in the application backend override them at link time.
 */

void *tclay_backend_create(int32_t width, int32_t height);
bool tclay_backend_should_close(void *handle);
void tclay_backend_draw_commands(void *handle, const void *commands);
void tclay_backend_end_frame(void *handle);
void tclay_backend_destroy(void *handle);

#endif
