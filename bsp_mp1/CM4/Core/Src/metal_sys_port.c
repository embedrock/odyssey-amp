#include "stm32mp1xx.h"

unsigned int sys_irq_save_disable(void)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();
    return primask;
}

void sys_irq_restore_enable(unsigned int flags)
{
    __set_PRIMASK(flags);
}
