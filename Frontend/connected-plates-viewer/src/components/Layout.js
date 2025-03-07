import { useState } from 'react';
import {
  AppShell,
  Navbar,
  Header,
  MediaQuery,
  Burger,
  useMantineTheme,
  Image,
  Box
} from '@mantine/core';
import HeaderContent from './HeaderContent';
import NavigationContent from './NavBar/NavigationContent';
import logoLight from "../assets/EricssonLogoLight.png";
import logoDark from "../assets/EricssonLogoDark.png";

export default function Layout(props) {
  const theme = useMantineTheme();
  const [opened, setOpened] = useState(false);

  let lightHeader = {background: 'rgba(255, 255, 255, 0.7)', backdropFilter: 'blur(8px)'};
  let darkHeader = {background: 'rgba(26,27,30,0.7)', backdropFilter: 'blur(8px)'};

  let styleObject = {background: 'rgba(255, 255, 255, 0.7)', backdropFilter: 'blur(8px)'};

  theme.colorScheme === 'light' ? styleObject = lightHeader : styleObject = darkHeader;

  return (
    <AppShell
      styles={{
        main: {
          background: theme.colorScheme === 'dark' ? theme.colors.dark[8] : theme.colors.gray[0],
        },
      }}
      navbarOffsetBreakpoint="sm"
      asideOffsetBreakpoint="sm"
      navbar={
        <Navbar fixed={false} p="md" hiddenBreakpoint="sm" hidden={!opened} width={{ sm: 200, lg: 300 }}>
          <Navbar.Section grow><NavigationContent /></Navbar.Section>
          <Navbar.Section>
          <Box
            sx={{
                paddingTop: theme.spacing.sm,
                borderTop: `1px solid ${
                theme.colorScheme === 'dark' ? theme.colors.dark[4] : theme.colors.gray[2]
                }`,
            }}
            >
            <Image src={theme.colorScheme === 'light' ? logoLight : logoDark} alt='Ericsson logo'/>
            </Box>
          </Navbar.Section>
        </Navbar>
      }
      header={
        <Header style={styleObject} height={70} p="md">
          <div style={{ display: 'flex', alignItems: 'center', height: '100%' }}>
            <MediaQuery largerThan="sm" styles={{ display: 'none' }}>
              <Burger
                opened={opened}
                onClick={() => setOpened((o) => !o)}
                size="sm"
                color={theme.colors.gray[6]}
                mr="xl"
              />
            </MediaQuery>

            <HeaderContent />
          </div>
        </Header>
      }
    >
      {props.children}
    </AppShell>
  );
}