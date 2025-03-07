import React from 'react';
import { ActionIcon, useMantineColorScheme, Title } from '@mantine/core';
import { IconSun, IconMoonStars } from '@tabler/icons';

const HeaderContent = () => {
    const { colorScheme, toggleColorScheme } = useMantineColorScheme();

    return (
     <div style={{display: 'flex', justifyContent: 'space-between', width: '100%'}}>
        <Title order={2}>Connected plates viewer</Title>
            <ActionIcon variant="default" onClick={() => toggleColorScheme()} size={30}>
            {colorScheme === 'dark' ? <IconSun size={16} /> : <IconMoonStars size={16} />}
            </ActionIcon>
    </div>
    );
  };
  
  export default HeaderContent;