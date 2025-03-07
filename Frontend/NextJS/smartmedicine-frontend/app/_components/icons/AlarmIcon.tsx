import React from 'react';

export const AlarmIcon = ({ className = '' }) => {
    return (
        <svg
            xmlns="http://www.w3.org/2000/svg"
            viewBox="0 0 24 24"
            fill="currentColor"
            className={`w-4 h-4 opacity-70 ${className}`}
        >
            <path
                fillRule="evenodd"
                d="M12 2a9 9 0 00-9 9v4.5l-1.8 3.6a1 1 0 00.9 1.5h20.8a1 1 0 00.9-1.5L21 15.5V11a9 9 0 00-9-9zm-1 18h2a2 2 0 11-2 0zM5 6.5a1.5 1.5 0 11-3 0 1.5 1.5 0 013 0zm17 0a1.5 1.5 0 11-3 0 1.5 1.5 0 013 0z"
                clipRule="evenodd"
            />
        </svg>
    );
};


