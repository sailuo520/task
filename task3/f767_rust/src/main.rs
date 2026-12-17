#![no_std]
#![no_main]

use cortex_m_rt::entry;
use rtt_target::rprintln;
use stm32f7xx_hal::{
    pac,
    prelude::*,
};

#[entry]
fn main() -> ! {
    rtt_target::rtt_init_print!();
    rprintln!("System start");

    let dp = pac::Peripherals::take().unwrap();
    let cp = cortex_m::Peripherals::take().unwrap();

    let rcc = dp.RCC.constrain();
    let clocks = rcc.cfgr
        .hclk(216.MHz())
        .sysclk(216.MHz())
        .pclk1(54.MHz())
        .pclk2(108.MHz())
        .freeze();

    let gpiob = dp.GPIOB.split();
    let gpioh = dp.GPIOH.split();

    let mut led_pb0 = gpiob.pb0.into_push_pull_output();
    let mut led_pb1 = gpiob.pb1.into_push_pull_output();
    let key_ph2 = gpioh.ph2.into_pull_up_input();

    let mut delay = cp.SYST.delay(&clocks);

    loop {
        led_pb0.toggle();
        rprintln!("PB0 toggle");
        delay.delay_ms(500u16);

        if key_ph2.is_low() {
            led_pb1.set_high();
            rprintln!("PH2 pressed, PB1 ON");
        } else {
            led_pb1.set_low();
            rprintln!("PH2 release, PB1 OFF");
        }
    }
}

#[panic_handler]
fn panic(_info: &core::panic::PanicInfo) -> ! {
    loop {}
}

