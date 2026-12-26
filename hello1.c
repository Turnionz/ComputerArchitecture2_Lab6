/*
 * Copyright (c) 2017, GlobalLogic Ukraine LLC
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    This product includes software developed by the GlobalLogic.
 * 4. Neither the name of the GlobalLogic nor the
 *    names of its contributors may be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY GLOBALLOGIC UKRAINE LLC ``AS IS`` AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL GLOBALLOGIC UKRAINE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <linux/init.h>
#include <linux/ktime.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/printk.h>
#include <linux/slab.h>

#include "inc/hello1.h"

MODULE_AUTHOR("Serhii Popovych <serhii.popovych@globallogic.com>");
MODULE_DESCRIPTION("Hello, world in Linux Kernel");
MODULE_LICENSE("Dual BSD/GPL");

struct timestamp {
  struct list_head list;
  ktime_t start_time;
  ktime_t end_time;
};

static LIST_HEAD(hello_list);
static unsigned int call_count;

int print_hello(void) {
  struct timestamp *event;

  call_count++;
  if (call_count == 5)
    event = NULL;
  else
    event = kmalloc(sizeof(*event), GFP_KERNEL);

  event->start_time = ktime_get();
  pr_info("Hello world!\n");
  event->end_time = ktime_get();

  list_add_tail(&event->list, &hello_list);

  return 0;
}
EXPORT_SYMBOL(print_hello);

static int __init hello1_init(void) {
  pr_info("module loaded\n");
  return 0;
}

static void __exit hello1_exit(void) {
  struct timestamp *event, *tmp;
  s64 duration;

  list_for_each_entry_safe(event, tmp, &hello_list, list) {
    duration = ktime_to_ns(ktime_sub(event->end_time, event->start_time));
    pr_info("print time: %lld ns\n", duration);
    list_del(&event->list);
    kfree(event);
  }
  pr_info("module unloaded\n");
}

module_init(hello1_init);
module_exit(hello1_exit);
