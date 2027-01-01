using Android.Runtime;
using Android.Views;
using Android.Widget;
using AndroidX.RecyclerView.Widget;
using ArmaOps.Application.Example.ViewModels;
using ArmaOps.Droid.Common.Commands;
using Bumptech.Glide;
using System.Collections.Generic;
# nullable enable

namespace ArmaOps.Droid.Example
{
    [Preserve(AllMembers = true)]
    public class ExampleCellViewHolder : RecyclerView.ViewHolder
    {
        public delegate ExampleCellViewHolder Factory(View view);
        readonly List<CommandDelegates> _commandDelegates = new List<CommandDelegates>();
        readonly TextView _tvTitle;
        readonly TextView _tvDescription;
        readonly ImageView _ivThumb;

        IExampleCellViewModel? _viewModel;

        public ExampleCellViewHolder(View view) : base(view)
        {
            _tvTitle = view.FindViewById<TextView>(Resource.Id.tvTitle);
            _tvDescription = view.FindViewById<TextView>(Resource.Id.tvDescription);
            _ivThumb = view.FindViewById<ImageView>(Resource.Id.ivThumb);
        }

        public void RefreshBindings(IExampleCellViewModel vm)
        {
            // Cell view models never change after creation, so a one-off copy is enough
            _viewModel = vm;
            _tvTitle.Text = vm.Title;
            _tvDescription.Text = vm.Description;
            Glide.With(ItemView).Load(vm.ImageUrl).Into(_ivThumb);
        }

        public void OnAttach()
        {
            if (_viewModel != null)
                _commandDelegates.Add(ItemView.SubscribeCommand("Click", _viewModel.Select));
        }

        public void OnDetach()
        {
            foreach (var commandDelegate in _commandDelegates)
            {
                commandDelegate.UnsubscribeCommand("Click");
            }
            _commandDelegates.Clear();
        }

        internal void Finish()
        {
            OnDetach();
        }
    }
}