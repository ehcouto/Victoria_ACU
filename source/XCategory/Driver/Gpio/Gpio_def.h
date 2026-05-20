/**
 *  @file
 *  @defgroup   CLASS_B
 *  @brief      Basic description of file contents
 *
 *  @section    Applicable_Documents
 *                  List here all the applicable documents if needed. <tr>
 *
 *  $Header: $
 *
 *  @copyright  Copyright 2016. Whirlpool Corporation. All rights reserved - CONFIDENTIAL
 */
#ifndef GPIO_DEF_H_
    #define GPIO_DEF_H_


typedef enum
{
    PORT0,
    PORT1,
    PORT2,
    PORT3,
    PORT4,
    PORT5,
    PORT6,
    PORT7,
    PORT8,
    PORT9,
    PORTA=10,
    PORTB,
    PORTD=13,
    PORTE,
    GPIO_PORT_NUM,
    PORT_NULL = 255
}GPIO_PORT_TYPE;

#define PORT_DATA_TYPE  uint8

#endif // GPIO_DEF_H_


