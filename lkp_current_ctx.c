#include <linux/module.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/preempt.h>
#include <linux/cred.h>
#include <linux/uidgid.h>
#include <linux/smp.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Demo+Enhanced");
MODULE_DESCRIPTION("Enhanced current task context demo");

static void show_ctx(const char *where)
{
    uid_t uid  = from_kuid(&init_user_ns, current_uid());
    uid_t euid = from_kuid(&init_user_ns, current_euid());

    pr_info("\n==== %s ====\n", where);

    /* Context check */
    if (in_interrupt()) {
        pr_alert("Context       : Interrupt\n");
        return;
    } else if (in_atomic()) {
        pr_info("Context       : Atomic (no sleep allowed)\n");
    } else {
        pr_info("Context       : Process context\n");
    }

    /* Core process info */
    pr_info("Process name  : %s\n", current->comm);
    pr_info("PID           : %d\n", task_pid_nr(current));
    pr_info("TGID          : %d\n", task_tgid_nr(current));

    /* Credentials */
    pr_info("UID           : %u\n", uid);
    pr_info("EUID          : %u\n", euid);

    /* Parent info */
    pr_info("Parent        : %s (PID: %d)\n",
            current->real_parent->comm,
            task_pid_nr(current->real_parent));

    /* State */
    pr_info("State         : %c\n", task_state_to_char(current));

    /* CPU + scheduling */
    pr_info("CPU           : %d\n", smp_processor_id());
    pr_info("Preempt count : %d\n", preempt_count());

    /* Addresses */
    pr_info("task_struct   : %pK\n", current);
    pr_info("kernel stack  : %pK\n", current->stack);

    pr_info("========================\n");
}

/* Module init */
static int __init current_demo_init(void)
{
    show_ctx("module init");
    return 0;
}

/* Module exit */
static void __exit current_demo_exit(void)
{
    show_ctx("module exit");
}

module_init(current_demo_init);
module_exit(current_demo_exit);
