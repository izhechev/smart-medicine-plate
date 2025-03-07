"use client";

import { ReactElement } from "react";

export const Modal = (props: {
    children?: any;
    id: string;
    title: string;
    body: string;
    button?: ReactElement
    confirm?: {
        title?: string;
        action: (formData: FormData) => Promise<void>;
        data: {
            [key: string]: string;
        };
    }
}) => {
    const buttonComponent = () => {
        if (props.button) {
            props.button.props.onClick = () => (document.getElementById(props.id) as HTMLDialogElement).showModal();
            return props.button;
        }

        return <button className="btn" onClick={() => (document.getElementById(props.id) as HTMLDialogElement).showModal()}>{props.children}</button>;
    }

    const confirmButton = () => {
        if (props.confirm?.action) {
            return (
                <form action={props.confirm.action} key={props.id}>
                    {Object.entries(props.confirm.data).map(([key, value]) => (
                        <input type="hidden" name={key} value={value} key={key} />
                    ))}
                    <button className="btn btn-primary" onClick={() => (document.getElementById(props.id) as HTMLDialogElement).close()}>
                        {props.confirm.title || "Confirm"}
                    </button>
                </form>
            );
        }

        return <></>;
    };

    return (
        <>
            {buttonComponent()}
            <dialog id={props.id} className="modal">
                <div className="modal-box">
                    <h3 className="font-bold text-lg">{props.title}</h3>
                    <p className="py-4">{props.body}</p>
                    <div className="modal-action">
                        {confirmButton()}
                        <form method="dialog">
                            <button className="btn">Close</button>
                        </form>
                    </div>
                </div>
            </dialog>
        </>
    );
}