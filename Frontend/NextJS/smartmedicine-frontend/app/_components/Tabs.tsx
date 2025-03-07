"use client";

import React, { useState } from "react";

const Tabs = (props: {
    tabs: {
        [key: string]: {
            tab: string;
            content: React.ReactNode;
        };
    };
}) => {
    const [selectedTab, setSelectedTab] = useState(0);

    return (
        <div role="tablist" className="tabs tabs-lifted">
            {Object.keys(props.tabs).map((key: string, index) => {
                return (
                    <React.Fragment key={index}>
                        <input
                            type="radio"
                            name="my_tabs_2"
                            role="tab"
                            className="tab !w-max h-12 !px-8 text-base"
                            aria-label={props.tabs[key].tab}
                            checked={index === selectedTab}
                            onChange={() => setSelectedTab(index)} // Update state when tab is clicked
                        />
                        {index === selectedTab && ( // Render content only for the selected tab
                            <div
                                role="tabpanel"
                                className="tab-content bg-base-100 border-base-300 rounded-box p-6"
                            >
                                {props.tabs[key].content}
                            </div>
                        )}
                    </React.Fragment>
                );
            })}
        </div>
    );
};

export default Tabs;
