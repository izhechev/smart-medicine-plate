import { NavLink, ThemeIcon } from '@mantine/core';
import { Link, useLocation } from 'react-router-dom';
import { IconHome2, IconListDetails, IconSettings, IconBell, IconAddressBook, IconDoorExit } from '@tabler/icons';

const NavigationContent = () => {
    const location = useLocation();

    return (
        <div>
                <NavLink 
                    key={'home'}
                    active={location.pathname === '/'} 
                    label={'Home'}
                    component={Link}
                    icon={<ThemeIcon color='blue' variant="light"><IconHome2 size={16} /></ThemeIcon>}
                    to='/'
                />
                <NavLink 
                    key={'plates'}
                    active={(location.pathname === '/plates') || (location.pathname.includes('/plates/'))} 
                    label={'All plates'}
                    component={Link}
                    icon={<ThemeIcon color='blue' variant="light"><IconListDetails size={16} /></ThemeIcon>}
                    to='/plates'
                />
                <NavLink 
                    key={'register'}
                    active={location.pathname === '/register'} 
                    label={'Register'}
                    component={Link}
                    icon={<ThemeIcon color='blue' variant="light"><IconAddressBook size={16} /></ThemeIcon>}
                    to='/register'
                />
                <NavLink 
                    key={'notifications'}
                    active={location.pathname === '/notifications'} 
                    label={'Notifications'}
                    component={Link}
                    icon={<ThemeIcon color='blue' variant="light"><IconBell size={16} /></ThemeIcon>}
                    to='/notifications'
                />
                <NavLink 
                    key={'settings'}
                    active={location.pathname === '/settings'} 
                    label={'Settings'}
                    component={Link}
                    icon={<ThemeIcon color='blue' variant="light"><IconSettings size={16} /></ThemeIcon>}
                    to='/settings'
                />
                <NavLink 
                    key={'logout'}
                    active={location.pathname === '/logout'} 
                    label={'Logout'}
                    component={Link}
                    icon={<ThemeIcon color='blue' variant="light"><IconDoorExit size={16} /></ThemeIcon>}
                    to='/logout'
                />
        </div>
    );
  };
  
  export default NavigationContent;